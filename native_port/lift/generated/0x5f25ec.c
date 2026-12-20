#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z26Judge_MoveCursolSmartPhonetsi @ 0x4f25ec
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

static lift_x01 asm_4f25ec(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-192);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[1]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (68))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (64))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (60))), &t, 2); }
  x[9] = (uint32_t)(0x8fcULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8f8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = ((!fz && fn == fv)) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 4); x[22] = (uint64_t)t; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[11]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((sp + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (52))) + 4), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f2784;
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (40))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[21] = 0ULL;
  x[20] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0x270fULL);
  x[28] = (uint32_t)(0x6c0ULL);
  x[19] = (uint32_t)(0x270fULL);
  x[23] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[9]);
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (48))), &t, 4); }
  goto L_4f26cc;
L_4f26b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[21] = x[21] + (1);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = x[28] + (8);
  if (fz) goto L_4f27a4;
L_4f26cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 4), 4); x[10] = (uint64_t)t; }
  x[8] = x[8] + x[28];
  x[9] = x[8] + (32);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = ((!fz && fn == fv)) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[25] = (uint64_t)t; }
  if (x[25] == 0) goto L_4f26b8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (244))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (252))), 2); x[2] = (uint64_t)t; }
  x[3] = sp + (68);
  x[4] = sp + (64);
  x[0] = (uint32_t)((uint32_t)x[8] + (640));
  x[5] = sp + (60);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (2016))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint32_t)x[23]);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4f26b8;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[21]));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  x[27] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[27] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (64))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[21]));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[10] = (uint64_t)t; }
  x[20] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[19]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[21]));
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[19] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[21]));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (36))) + 4), &t, 4); }
  goto L_4f26b8;
L_4f2784:;
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (48))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (40))), &t, 4); }
L_4f27a4:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (28))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (28))) + 4), 4); x[9] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  if ((fn != fv)) goto L_4f2828;
  x[19] = 0ULL;
  x[21] = (uint32_t)(0ULL);
  x[20] = sp + (72);
  goto L_4f27e0;
L_4f27cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[19] = x[19] + (1);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4f2820;
L_4f27e0:;
  x[8] = x[8] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[23] = (uint64_t)t; }
  if (x[23] == 0) goto L_4f27cc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (244))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (252))), 2); x[2] = (uint64_t)t; }
  x[3] = sp + (68);
  x[4] = sp + (64);
  x[0] = (uint32_t)((uint32_t)x[8] + (540));
  x[5] = sp + (60);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4f27cc;
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[20] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[21] << 2))), &t, 4); }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  goto L_4f27cc;
L_4f2820:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[9] = (uint64_t)t; }
  goto L_4f2830;
L_4f2828:;
  x[9] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
L_4f2830:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f2844;
  x[19] = (uint32_t)(0ULL);
  goto L_4f287c;
L_4f2844:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f2858;
  x[19] = (uint32_t)(0x1ULL);
  goto L_4f287c;
L_4f2858:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f286c;
  x[19] = (uint32_t)(0x2ULL);
  goto L_4f287c;
L_4f286c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x3ULL);
  x[19] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(~0ULL));
L_4f287c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4f28a0;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
L_4f28a0:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327cf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager20IsChangeTargetButtonEv
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint32_t)x[0]);
  if ((fn != fv)) goto L_4f2910;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f2910;
  x[9] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[20] & 0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)(((uint32_t)x[21]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[21]) : 0);
  x[10] = sp + (72);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 2))), 4); x[22] = (uint64_t)t; }
  if (x[21] != 0) goto L_4f28fc;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[19]), &t, 8); }
L_4f28fc:;
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[21] + (104))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[8] + (6644))), &t, 2); }
L_4f2910:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_4f291c;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 4), 4); x[11] = (uint64_t)t; }
  goto L_4f29a0;
L_4f291c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 4), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 13) & 1) != 0) goto L_4f2950;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  if ((((uint32_t)x[8] >> 15) & 1) != 0) goto L_4f2964;
  if ((((uint32_t)x[8] >> 12) & 1) != 0) goto L_4f2978;
  if ((((uint32_t)x[8] >> 14) & 1) != 0) goto L_4f298c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[22]);
  if ((!fz && fn == fv)) goto L_4f29c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  goto L_4f29c0;
L_4f2950:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[8] = (uint64_t)t; }
  goto L_4f299c;
L_4f2964:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  goto L_4f299c;
L_4f2978:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[8] = (uint64_t)t; }
  goto L_4f299c;
L_4f298c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[8] = (uint64_t)t; }
L_4f299c:;
  x[22] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_4f29a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2040ULL);
  x[10] = (uint32_t)(0x4ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[22]);
  if ((!fz && fn == fv)) goto L_4f29c8;
L_4f29c0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
L_4f29c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f29f8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_4f29f8:;
  abort();
  x[19] = x[0];
  x[0] = x[21];
  goto L_4f2a10;
L_4f2a10:;
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4f25ec(0x4f25ecUL, (void *)&asm_4f25ec);
