#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z22EnchantObject_Control2Pv @ 0x562a50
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

static lift_x01 asm_562a50(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c90UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[20] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 2); x[26] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[21] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[26];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  if (!fz) goto L_562ba0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (200))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 1); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_562ba0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_562ba0;
  x[8] = x[8] >> 1;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_562b08;
  x[11] = x[9] + (x[21] << 4);
  x[10] = -(x[8] << 4);
  x[11] = x[11] + (-16);
  x[12] = x[21];
L_562af4:;
  { u128 t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 16); v[0] = (u128)t; }
  x[12] = x[12] + (-1);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[11]), &t, 16); }
  x[11] = x[11] + (-16);
  if ((!fz && fn == fv)) goto L_562af4;
L_562b08:;
  if ((uint32_t)x[8] == 0) goto L_562b44;
  x[10] = (uint32_t)(0ULL);
  x[9] = x[9] + (13);
L_562b14:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (-5))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (-3))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (200))), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (-1))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (-13))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 1); }
  x[9] = x[9] + (16);
  if (!fz) goto L_562b14;
L_562b44:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_562ba0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[10] = x[9] + (13);
L_562b58:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_562b74;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + (16);
  if (!fz) goto L_562b58;
  x[8] = (uint32_t)((uint32_t)x[26]);
L_562b74:;
  if ((uint32_t)x[8] == 0) goto L_562ba0;
  x[10] = (uint32_t)(0ULL);
  x[9] = x[9] + (13);
L_562b80:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[11] >> 1);
  x[12] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[12] / (uint32_t)x[8]) : 0);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 1); }
  x[9] = x[9] + (16);
  if (!fz) goto L_562b80;
L_562ba0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (56))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = sp + (96);
  x[5] = sp + (92);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_562bf0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 2);
  x[9] = x[9] + (4);
L_562bf0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[13] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (40))), &t, 8); }
  if (x[10] == 0) goto L_562c14;
  x[9] = (uint32_t)((uint32_t)x[10] << 1);
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2);
  x[8] = x[8] + (4);
L_562c14:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (32))), 1); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (33))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (34))), 1); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[25] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[11] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[10] = (uint32_t)(0x6520ULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6136))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6492))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (40))), &t, 4); }
  x[10] = (uint32_t)(0x6020ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 4); }
  x[10] = (uint32_t)(0x604fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x200000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  x[10] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (28))), &t, 4); }
  x[10] = (uint32_t)(0x654fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (52))), &t, 4); }
  if ((fn != fv)) goto L_562d80;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_562d04;
  x[10] = 0ULL;
  goto L_562d4c;
L_562d04:;
  x[10] = x[26] & 0xfffffffeULL;
  x[11] = x[19] + (29);
  x[12] = x[10];
  goto L_562d20;
L_562d14:;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[11] = x[11] + (32);
  if (fz) goto L_562d44;
L_562d20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (-16))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[13] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_562d34;
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[11] + (-16))), &t, 1); }
L_562d34:;
  if ((uint32_t)x[13] == 0) goto L_562d14;
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)(x[11]), &t, 1); }
  goto L_562d14;
L_562d44:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_562d80;
L_562d4c:;
  x[11] = x[19] + (x[10] << 4);
  x[11] = x[11] + (13);
  x[10] = x[26] - x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_562d74;
L_562d60:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[11] = x[11] + (16);
  if (fz) goto L_562d80;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_562d60;
L_562d74:;
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 1); }
  goto L_562d60;
L_562d80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_563190;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  x[13] = (uint32_t)(0x6820ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x200000ULL);
  x[10] = x[10] + (x[11] << 3);
  x[14] = (uint32_t)(0x684fULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[26] + (-1));
  x[10] = x[10] + (128);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (13))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 1); x[12] = (uint64_t)t; }
  x[21] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[7] = (uint32_t)(0ULL);
  x[17] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[23] >> 10));
  x[28] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[28] >> 10));
  x[16] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[22] >> 10));
  x[1] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[27] >> 10));
  x[27] = x[19] + (24);
  x[15] = (uint32_t)((uint32_t)x[26] + (-3));
  x[13] = (uint32_t)(((uint32_t)x[12]) ? ((uint32_t)x[8] / (uint32_t)x[12]) : 0);
  x[25] = (uint32_t)(((uint32_t)x[12]) ? ((uint32_t)x[9] / (uint32_t)x[12]) : 0);
  x[24] = (uint32_t)(((uint32_t)x[12]) ? ((uint32_t)x[10] / (uint32_t)x[12]) : 0);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (28))), &t, 4); }
L_562e10:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (5))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_563118;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((sp + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (68))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (21))), 1); x[22] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[1]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[3] = x[29] + (-92);
  x[4] = sp + (96);
  x[5] = sp + (92);
  x[19] = (uint32_t)((uint32_t)x[17]);
  x[23] = (uint32_t)((uint32_t)x[7]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (80))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (-8))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_562e84;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 2);
  x[8] = x[8] + x[9];
  x[9] = x[8] + (4);
  goto L_562e88;
L_562e84:;
  x[9] = x[8] + x[9];
L_562e88:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[23]);
  if (x[8] == 0) goto L_562ea8;
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[8] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 2);
  x[9] = x[8] + (4);
L_562ea8:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[16] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[16]);
  x[10] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[12] = (uint32_t)((uint32_t)x[13] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[15] = (uint64_t)t; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] >> 10));
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[13] >> 10));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[13] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[14] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[12] >> 10));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[14]));
  x[7] = (uint32_t)((uint32_t)x[7] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[12] >> 10));
  x[14] = (uint32_t)((uint32_t)x[8]);
  x[13] = (uint32_t)((uint32_t)x[8]);
  if (fz) goto L_562f64;
  if ((uint32_t)x[22] == 0) goto L_562f64;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (5))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (20))) + 0), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (20))) + 4), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 1); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[15]);
  x[16] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[16]);
  x[8] = (uint32_t)(((uint32_t)x[13]) ? ((uint32_t)x[14] / (uint32_t)x[13]) : 0);
  x[14] = (uint32_t)(((uint32_t)x[13]) ? ((uint32_t)x[15] / (uint32_t)x[13]) : 0);
  x[13] = (uint32_t)(((uint32_t)x[13]) ? ((uint32_t)x[16] / (uint32_t)x[13]) : 0);
L_562f64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (35))), 1); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_56306c;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (68))) + 0), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (68))) + 4), 4); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[2] = (uint32_t)((uint32_t)x[25] & 0xffULL);
  x[16] = (uint32_t)((uint32_t)x[26] << 16);
  x[3] = (uint32_t)((uint32_t)x[3] & 0xffULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xff00ULL) | (((uint32_t)x[2] << 8) & 0xff00ULL));
  x[16] = (uint32_t)((uint32_t)x[16] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[5] << 0));
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xff0000ULL) | (((uint32_t)x[3] << 16) & 0xff0000ULL));
  x[5] = (uint32_t)((uint32_t)x[14] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((x[20] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[20] + (20))) + 4), &t, 4); }
  x[1] = (uint32_t)((uint32_t)x[2] << 6);
  x[4] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[2] = (uint32_t)((uint32_t)x[3] >> 2);
  x[3] = (uint32_t)((uint32_t)x[5] << 6);
  x[1] = (uint32_t)((uint32_t)x[1] & 0x3f00ULL);
  x[16] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xff00ULL) | (((uint32_t)x[5] << 8) & 0xff00ULL));
  x[3] = (uint32_t)((uint32_t)x[3] & 0x3f00ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0x3fULL) | (((uint32_t)x[24] >> 2) & 0x3fULL));
  x[15] = (uint32_t)((uint32_t)x[28] << 16);
  x[17] = (uint32_t)((uint32_t)x[10] << 16);
  x[6] = (uint32_t)((uint32_t)x[12] << 16);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xff0000ULL) | (((uint32_t)x[16] << 16) & 0xff0000ULL));
  x[16] = (uint32_t)((uint32_t)x[16] >> 2);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0x3fULL) | (((uint32_t)x[8] >> 2) & 0x3fULL));
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0x3f0000ULL) | (((uint32_t)x[2] << 16) & 0x3f0000ULL));
  x[15] = (uint32_t)((uint32_t)x[15] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[19] << 0));
  x[17] = (uint32_t)((uint32_t)x[17] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0));
  x[6] = (uint32_t)((uint32_t)x[6] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0));
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0x3f0000ULL) | (((uint32_t)x[16] << 16) & 0x3f0000ULL));
  x[16] = (uint32_t)((uint32_t)x[1] | 0x3e000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[20] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)(((x[20] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[20] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[20] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[20] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[20] + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1384))), 8); x[16] = (uint64_t)t; }
  x[17] = x[16] + (56);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[15] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[15] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[16] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[16] + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[16] + (48))), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (32))), 8); x[15] = (uint64_t)t; }
  x[15] = (x[15] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[16]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (32))), 8); x[15] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[1] + (32))), &t, 8); }
  if ((uint32_t)x[21] != 0) goto L_5630fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (28))), &t, 4); }
  x[15] = (uint32_t)(0x6d20ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (40))), &t, 4); }
  x[15] = (uint32_t)(0x6d4fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (52))), &t, 4); }
  goto L_5630fc;
L_56306c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1384))), 8); x[16] = (uint64_t)t; }
  x[17] = x[16] + (40);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[15] + (1384))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[17] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[16] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[16] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[16] + (20))), &t, 2); }
  x[15] = (uint32_t)(0x3a000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[16] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[15] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[16] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[16] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[16] + (30))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[16] + (18))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[15] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[16] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[16] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[16] + (16))), &t, 1); }
  x[15] = x[15] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[16] + (17))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[16] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[16] + (26))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[16] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[16] + (33))), &t, 1); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[16]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[16] + (34))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (32))), 8); x[15] = (uint64_t)t; }
  x[15] = x[15] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[16]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (32))), 8); x[15] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[17] + (32))), &t, 8); }
L_5630fc:;
  x[24] = (uint32_t)((uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[14]);
  x[1] = (uint32_t)((uint32_t)x[12]);
  x[16] = (uint32_t)((uint32_t)x[11]);
  x[28] = (uint32_t)((uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[9]);
L_563118:;
  if ((uint32_t)x[8] != 0) goto L_563134;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[21] + (2));
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[27] = x[27] + (16);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_562e10;
L_563134:;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_563190;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[4] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[19] = (uint64_t)t; }
  x[9] = x[19] + (16);
  x[0] = x[19];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (32))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (32))), 8); x[8] = (uint64_t)t; }
  x[19] = (x[19] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[10] + (32))), &t, 8); }
  goto L_5631a4;
L_563190:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c90UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5631a4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5631a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5631d8;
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
L_5631d8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_562a50(0x562a50UL, (void *)&asm_562a50);
