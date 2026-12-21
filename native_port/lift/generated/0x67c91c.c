#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z19IceNeedle_ControlSpPv @ 0x57c91c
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

static lift_x01 asm_57c91c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-288);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  x[29] = sp + (272);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (60))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_57c960;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 2); }
  goto L_57d540;
L_57c960:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[0] = (uint64_t)t; }
  x[3] = sp + (108);
  x[4] = sp + (104);
  x[5] = sp + (100);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (71))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[22] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5aULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (71))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[28] = (uint64_t)t; }
  x[0] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5455d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_CamDefencerP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2195))), 1); x[0] = (uint64_t)t; }
  x[1] = sp + (76);
  x[2] = sp + (72);
  x[3] = sp + (68);
  x[4] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 2); x[26] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x19ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[21] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  x[23] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (52))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (52))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_57ccd8;
  x[10] = 0x57ca28ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915f98UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915f98UL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  switch (x[10]) { case 0x57ca28ULL: goto L_57ca28; case 0x57ca50ULL: goto L_57ca50; case 0x57ca98ULL: goto L_57ca98; case 0x57cac0ULL: goto L_57cac0; case 0x57cca8ULL: goto L_57cca8; default: abort(); }  // jump table
L_57ca28:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  if ((fn != fv)) goto L_57d570;
  x[8] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
  goto L_57cccc;
L_57ca50:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (73))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_57d540;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (2185))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52c70UL)), &t, 1); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_57d540;
L_57ca98:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_57ccb8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3cULL);
  x[10] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (52))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (11))), &t, 1); }
  goto L_57ccb8;
L_57cac0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (3188))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b2aULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 1); }
  if ((!fz && fn == fv)) goto L_57cccc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (50))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (10));
  x[10] = (uint32_t)((uint32_t)x[8] & 0xfULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (52))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (11))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[11] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[10] = (uint64_t)t; }
  x[12] = x[11] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_57cccc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + x[10];
  x[8] = x[8] + x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (20))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] + (1279));
  x[21] = x[8] + (30);
  x[8] = (uint32_t)((uint32_t)x[11] + (1024));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((sp + (44))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] + (2048));
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (24))), &t, 8); }
  x[22] = 0ULL;
  x[24] = x[25] + (148);
  x[10] = x[25] + (164);
  x[23] = (uint32_t)(0x400ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  x[20] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (32))), &t, 8); }
L_57cb6c:;
  x[8] = (uint32_t)(0x6667ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[23] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 33);
  x[26] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[28] = x[12];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 1));
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (-80))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (x[20] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[10] + (1024));
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (-64))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  x[10] = (uint32_t)(0x1fffULL);
  x[8] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 13);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (-16))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (36));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[22] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (-32))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 1); x[8] = (uint64_t)t; }
  x[22] = x[22] + (1);
  x[12] = x[28];
  x[23] = (uint32_t)((uint32_t)x[23] + (-64));
  x[21] = x[21] + (14);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[24] + (2);
  if (!fc) goto L_57cb6c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[23] = (uint64_t)t; }
  goto L_57cccc;
L_57cca8:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_57ccb8;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (11))), &t, 1); }
L_57ccb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_57cccc;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 1); }
L_57cccc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_57cd5c;
L_57ccd8:;
  x[8] = 0ULL;
  x[9] = x[25] + (164);
  x[10] = x[25] + (84);
  goto L_57ccf8;
L_57cce8:;
  x[8] = x[8] + (2);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (1);
  if (fz) goto L_57cd5c;
L_57ccf8:;
  x[11] = x[10] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (64))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (48))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (-16))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-5));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (64))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (-16))), &t, 2); }
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 2); }
  if ((((uint32_t)x[13] >> 31) & 1) == 0) goto L_57cd34;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (x[8] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[11] + (48))), &t, 2); }
L_57cd34:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (32))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 2); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_57cce8;
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 1); }
  goto L_57cce8;
L_57cd5c:;
  x[8] = 0ULL;
  x[0] = (uint32_t)((uint32_t)x[23] << 8);
  x[9] = (uint32_t)(0x5ULL);
  x[10] = (uint32_t)(0x2ULL);
  x[11] = (uint32_t)(0xffULL);
  x[12] = sp + (112);
  goto L_57cd90;
L_57cd78:;
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[13]), &t, 1); }
L_57cd84:;
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_57ce30;
L_57cd90:;
  x[14] = x[25] + x[8];
  x[13] = x[14];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13] + (40)), 1); x[15] = (uint64_t)t; }
  x[13] = x[13] + (40);
  if ((uint32_t)x[15] == 0) goto L_57cdb0;
  x[15] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[15]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[13]), &t, 1); }
  if (!fz) goto L_57cd84;
L_57cdb0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14] + (32)), 1); x[15] = (uint64_t)t; }
  x[14] = x[14] + (32);
  if ((uint32_t)x[15] == 0) goto L_57cdd4;
  x[15] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[15]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[14]), &t, 1); }
  if (fz) goto L_57cdd4;
  x[13] = x[25] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (24))), 1); x[15] = (uint64_t)t; }
  goto L_57cdfc;
L_57cdd4:;
  x[16] = x[25] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[16] + (24)), 1); x[15] = (uint64_t)t; }
  x[16] = x[16] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[15] + (1));
  x[17] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)(x[14]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[16]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (67))), 1); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[15] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_57cd78;
L_57cdfc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[13] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[15]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_57ce24;
  x[14] = (uint32_t)(0ULL);
  x[15] = (uint32_t)((uint32_t)x[15] & 0xffULL);
L_57ce10:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[16] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = x[13] + x[16];
  if (!fc) goto L_57ce10;
L_57ce24:;
  x[13] = x[13] + (20);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[12] + (x[8] << 3))), &t, 8); }
  goto L_57cd84;
L_57ce30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (69))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_57ce40;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (69))), &t, 1); }
L_57ce40:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (70))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_57ce50;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (70))), &t, 1); }
L_57ce50:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ab6ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_57d524;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (20))), &t, 4); }
  x[20] = 0ULL;
  x[23] = 0ULL;
  x[8] = x[8] + (x[9] << 3);
  x[22] = (uint32_t)((uint32_t)x[0] | 0x80ULL);
  x[8] = x[8] + (168);
  x[21] = x[25] + (260);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  goto L_57ceac;
L_57ce94:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (-20))), &t, 1); }
L_57ce9c:;
  x[20] = x[20] + (6);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x18ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (1);
  if (fz) goto L_57cfe8;
L_57ceac:;
  x[9] = x[21] + x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-20))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_57ce94;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-16))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_57ce9c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (x[23] << 0))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (x[23] << 0))), &t, 1); }
  if (!fz) goto L_57cf1c;
  x[10] = x[21] + x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-12))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (-8))), &t, 1); }
  if (!fz) goto L_57cefc;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (-16))), &t, 1); }
  goto L_57ce9c;
L_57cefc:;
  x[8] = x[21] + (x[23] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-76))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint64_t)t; }
  x[9] = x[9] + x[11];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (-76))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (-4))), &t, 1); }
L_57cf1c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = x[21] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (-42))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (-44))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[10] + (1024));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 1))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[9] = x[21] + x[23];
  x[15] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[13]);
  x[15] = (uint32_t)(-(uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14] * (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10] * (uint32_t)x[12]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-12))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[14] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-8))), 1); x[15] = (uint64_t)t; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[14]));
  x[14] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (108))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (104))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[3] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[13] >> 12);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[26] * (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[14] - ((uint32_t)x[10] >> 12));
  if (!fz) goto L_57cfb0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-4))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? ((uint32_t)x[8] / (uint32_t)x[9]) : 0);
  goto L_57cfb4;
L_57cfb0:;
  x[8] = (uint32_t)(0x80ULL);
L_57cfb4:;
  x[9] = x[21] + (x[23] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (-76))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  x[12] = (uint32_t)(0x101ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x10000ULL);
  x[7] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[5] = x[9] + (20);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_57ce9c;
L_57cfe8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (178))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 1); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[21] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (108))), 2); x[24] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (104))), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (48))), &t, 4); }
  if ((fn != fv)) goto L_57d0b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (28))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 8); x[11] = (uint64_t)t; }
  x[5] = sp + (80);
  x[2] = (uint32_t)((uint32_t)x[23]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (88))), &t, 4); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (176))), 2); x[11] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (88))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (172))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[10] >> 10);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (92))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (33))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (174))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 10);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (93))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (180))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] << 7);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x101ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x10000ULL);
  x[7] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[1] = (uint32_t)((uint32_t)x[24] - (uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_57d0b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (73))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (32))), &t, 4); }
  if ((uint32_t)x[8] != 0) goto L_57d198;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (64))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (66))), 1); x[27] = (uint64_t)t; }
  x[26] = 0ULL;
  x[24] = x[8] & 0xfffULL;
  x[28] = (uint32_t)((uint32_t)x[9] + (8));
  goto L_57d0e4;
L_57d0d8:;
  x[26] = x[26] + (1);
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_57d198;
L_57d0e4:;
  x[8] = x[25] + x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_57d0d8;
  x[8] = x[25] + (x[26] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x801ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_57d0d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[24] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  x[12] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[12] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[12] = sp + (112);
  x[8] = (uint32_t)((0 - (uint32_t)x[8] * (uint32_t)x[10]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[26] << 3))), 8); x[5] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 2));
  x[10] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[11] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[7] = (uint32_t)(0x8080ULL);
  x[1] = (uint32_t)((uint32_t)x[28] + (uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  x[2] = (uint32_t)((uint32_t)x[23] + (uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[4] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_57d0d8;
L_57d198:;
  if ((uint32_t)x[20] == 0) goto L_57d1b4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[10] = (uint64_t)t; }
L_57d1a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[20] = (uint64_t)r; }
  x[20] = (uint32_t)x[20];
  x[21] = x[21] + x[8];
  if (!fz) goto L_57d1a0;
  goto L_57d1b8;
L_57d1b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[10] = (uint64_t)t; }
L_57d1b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
  if ((uint32_t)x[26] == 0) goto L_57d3c8;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)(0ULL);
  x[27] = (uint32_t)((uint32_t)x[23] & 0xffffULL);
  x[28] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x480ULL);
  x[22] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[9] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  x[23] = x[21] + (20);
  x[21] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 4); }
  goto L_57d238;
L_57d218:;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[25] + (16))), &t, 8); }
L_57d21c:;
  x[8] = x[23] + (24);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[9] = (uint64_t)t; }
  x[23] = x[23] + (14);
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[23] = (fz) ? (uint64_t)x[23] : (uint64_t)(x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_57d3d0;
L_57d238:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_57d260;
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[20] << ((uint32_t)x[8] & 31));
  x[11] = x[25] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (100))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  goto L_57d268;
L_57d260:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0ULL);
L_57d268:;
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[11] = x[25] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11] + (164)), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (164);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_57d21c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0x400ULL);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (4))), &t, 2); }
  if (!fc) goto L_57d2a8;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  goto L_57d2ac;
L_57d2a8:;
  x[9] = (uint32_t)(0x80ULL);
L_57d2ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (71))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xaaabULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[11] = (uint32_t)(0x5556ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x55550000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[21]));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[23]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x101ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x10000ULL);
  x[7] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  if ((uint32_t)x[10] == 0) goto L_57d308;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (6))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (86))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (80))), &t, 8); }
  if (!fz) goto L_57d334;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (108))), 2); x[28] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (104))), 2); x[27] = (uint64_t)t; }
  goto L_57d3a4;
L_57d308:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_57d218;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[28]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_57d218;
L_57d334:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (92))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (93))), 1); x[10] = (uint64_t)t; }
  x[8] = x[25] + (x[8] << 1);
  x[13] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(-((uint32_t)x[9] >> 1));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (88))), &t, 2); }
  x[9] = (uint32_t)(-((uint32_t)x[10] >> 1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (90))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (84))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (108))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (104))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[24]);
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 16);
  x[27] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[8] >> 16));
  x[28] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12] * (uint32_t)x[9]);
L_57d3a4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[28]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  x[5] = sp + (80);
  x[4] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_57d21c;
L_57d3c8:;
  x[8] = (uint32_t)(0x480ULL);
  x[22] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
L_57d3d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (69))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[23] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (108))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (104))), 2); x[20] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x59ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_57d484;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_57d41c;
  if ((uint32_t)x[8] == 0) goto L_57d484;
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0xa2e9ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 35);
  goto L_57d448;
L_57d41c:;
  x[10] = (uint32_t)(0x5aULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[11] = (uint32_t)(0x10ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0xa2e9ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
L_57d448:;
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[23] + (-64));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 8); x[5] = (uint64_t)t; }
  x[8] = (uint32_t)(0xcULL);
  x[7] = (uint32_t)(0x8080ULL);
  x[1] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[26] * (uint32_t)x[8]);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_57d484:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (70))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_57d524;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_57d4bc;
  if ((uint32_t)x[8] == 0) goto L_57d524;
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0xa2e9ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 35);
  goto L_57d4e8;
L_57d4bc:;
  x[10] = (uint32_t)(0x5aULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[11] = (uint32_t)(0x10ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0xa2e9ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
L_57d4e8:;
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[23] + (64));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 8); x[5] = (uint64_t)t; }
  x[8] = (uint32_t)(0xfffffffffffffff4ULL);
  x[7] = (uint32_t)(0x8080ULL);
  x[1] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[26] * (uint32_t)x[8]);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_57d524:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (178))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_57d540;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (172))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (178))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (24));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (172))), &t, 2); }
L_57d540:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_57d784;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (288);
  return lift_x01{x[0], x[1]};
L_57d570:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x400ULL);
  x[13] = (uint32_t)(0x4ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (62))), &t, 2); }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (-6));
  x[12] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (52))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (64))), &t, 2); }
  if ((fn != fv)) goto L_57cccc;
  x[11] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (52))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (11))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (180))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b2aULL);
  x[1] = (uint32_t)(0ULL);
  x[6] = x[28];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (178))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (3188))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (316))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x1000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[4] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[3] = (uint64_t)t; }
  x[5] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x57d788UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15HitJudgementSuoiiiP16ANIME_DATAHEADERiiP11CHAR_ACTION
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_57d768;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (73))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (428))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915fa8UL) + (x[8] << 2))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[9] = x[22] + x[10] * x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (460))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (73))), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915fbcUL) + (x[8] << 2))), 4); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[22];
  x[1] = x[28];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (462))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2058))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x19f8ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (2058))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (2222))), &t, 1); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x915fbcUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5293bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Attack_SuccessP11CHAR_ACTIONS0_ii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b2aULL);
  x[10] = (uint32_t)(0xc0ULL);
  x[11] = (uint32_t)(0xffd8ULL);
  x[8] = x[8] + x[9];
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x280000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (216))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[25] + (184))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[25] + (184))) + 8), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (240))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (252))), &t, 1); }
  x[9] = (uint32_t)(0x10ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (3))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (241))), &t, 1); }
  x[9] = (uint32_t)(0x23ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x3c0000ULL);
  x[12] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (222))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (260))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (256))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[25] + (244))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (253))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (3))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffecULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x500000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (228))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (261))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (257))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[25] + (200))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[25] + (200))) + 8), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (242))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[25] + (245))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (254))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x30ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (243))), &t, 1); }
  x[11] = (uint32_t)(0xfULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x640000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (234))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[25] + (246))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (255))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (262))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (258))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (3))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (247))), &t, 1); }
  x[11] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (263))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (259))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (15))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (17))), &t, 1); }
L_57d768:;
  x[0] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  goto L_57cccc;
L_57d784:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_57c91c(0x57c91cUL, (void *)&asm_57c91c);
