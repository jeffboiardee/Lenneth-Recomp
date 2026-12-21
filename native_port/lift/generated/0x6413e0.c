#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z19TargetCursolControlPm @ 0x5413e0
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

static lift_x01 asm_5413e0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b37ULL);
  x[10] = (uint32_t)(0x19c8ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  x[21] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = x[8] + x[10];
  if ((uint32_t)x[9] == 0) goto L_541438;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (367))), &t, 1); }
L_541438:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5414ac;
L_541444:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc5276cUL)), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1040UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5276cUL)), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[11] = (uint64_t)t; }
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((uint32_t)x[11] != 0) goto L_541d80;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6598))), 2); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_541d80;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_541d80;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[10]);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_541d80;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5414e0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5414f8;
  x[11] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  goto L_541540;
L_5414ac:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_541d80;
  x[11] = 0ULL;
  x[12] = x[8] + (1760);
L_5414c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 3))), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (2016))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5414f0;
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5414c0;
  goto L_541d80;
L_5414e0:;
  x[12] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_541568;
  goto L_541d80;
L_5414f0:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6644))), &t, 2); }
  goto L_541444;
L_5414f8:;
  x[11] = x[10] & 0xfffffffffffffffeULL;
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[14] = x[8] + (1768);
  x[15] = x[11];
L_54150c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 0), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 8), 8); x[17] = (uint64_t)t; }
  x[14] = x[14] + (16);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (2016))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (2016))), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  if (!fz) goto L_54150c;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  if (fz) goto L_541560;
L_541540:;
  x[13] = x[8] + (1760);
L_541544:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[11] << 3))), 8); x[14] = (uint64_t)t; }
  x[11] = x[11] + (1);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2016))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_541544;
L_541560:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_541d80;
L_541568:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[22] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (1900))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_54159c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_54159c:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (2384))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_541788;
  x[9] = (uint32_t)(0x270fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  x[28] = 0ULL;
  x[21] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0xffffULL);
  x[14] = (uint32_t)(0x1b2fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  x[26] = (uint32_t)(0x270fULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (40))), &t, 4); }
  goto L_5416c4;
L_5415ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  x[14] = (uint32_t)(0x1b2fULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[8]), &t, 8); }
L_5415fc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 4), 4); x[12] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (2384))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[26] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[27]));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[28]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[20] + (x[9] << 2);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[9] + (2388))), &t, 4); }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[27]));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (28))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (2384))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[28]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[20] + (x[11] << 2);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2420))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2384))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[28]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  x[13] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2384))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[23]);
  x[21] = (uint32_t)((uint32_t)x[24]);
  x[27] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[28]));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = sp + (72);
  x[21] = (uint32_t)((uint32_t)x[24] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 2))), &t, 4); }
L_5416b4:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[28] = x[28] + (1);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5417a8;
L_5416c4:;
  x[9] = x[8] + (x[28] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[19] = (uint64_t)t; }
  x[11] = (uint32_t)(0x21c0000ULL);
  x[0] = sp + (64);
  x[1] = sp + (56);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (252))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[2] = sp + (52);
  x[9] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] << 16));
  x[11] = (uint32_t)(0x180ULL);
  x[10] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[10] << 1));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 15));
  x[9] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[9] >> 16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (66))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[9] + (-1920));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (64))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[14] << 0))), 1); x[8] = (uint64_t)t; }
  x[3] = sp + (48);
  x[22] = (uint32_t)(0x1b2fULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_541780;
  x[23] = (uint32_t)((uint32_t)x[27]);
  x[24] = (uint32_t)((uint32_t)x[21]);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (56))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (58))), 2); x[21] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6854))), 2); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 1); x[19] = (uint64_t)t; }
  x[14] = (uint32_t)(0x1b2fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_5415fc;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  goto L_5415ec;
L_541780:;
  x[14] = (uint32_t)(0x1b2fULL);
  goto L_5416b4;
L_541788:;
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (40))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
  x[9] = (uint32_t)(0xffffULL);
  x[21] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  x[27] = (uint32_t)(0xffffULL);
L_5417a8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[28] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[20] = (uint64_t)t; }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[20] != 0) goto L_5417e4;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
L_5417e4:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327cf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager20IsChangeTargetButtonEv
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[24]);
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_541810;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_541844;
  x[8] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5418d0;
  goto L_5418f8;
L_541810:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  if ((((uint32_t)x[22] >> 13) & 1) != 0) goto L_541860;
  if ((((uint32_t)x[22] >> 15) & 1) != 0) goto L_541870;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  if ((((uint32_t)x[22] >> 12) & 1) != 0) goto L_5418a4;
  if ((((uint32_t)x[22] >> 14) & 1) == 0) goto L_5418f8;
  x[11] = (uint32_t)((uint32_t)x[28] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[27] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5418b0;
  goto L_541e74;
L_541844:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_541888;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5418d0;
  goto L_5418f8;
L_541860:;
  x[10] = (uint32_t)((uint32_t)x[28] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[24] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_54187c;
  goto L_5418b0;
L_541870:;
  x[10] = (uint32_t)((uint32_t)x[28] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5418b0;
L_54187c:;
  x[27] = (uint32_t)(0x1ULL);
  x[28] = (uint32_t)((uint32_t)x[9]);
  goto L_5418fc;
L_541888:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5418b8;
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5418d0;
  goto L_5418f8;
L_5418a4:;
  x[11] = (uint32_t)((uint32_t)x[28] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_541e74;
L_5418b0:;
  x[27] = (uint32_t)(0x1ULL);
  goto L_5418f0;
L_5418b8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5418f8;
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5418f8;
L_5418d0:;
  x[8] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)(((uint32_t)x[21]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[21]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10] * (uint32_t)x[21]);
  x[10] = sp + (72);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)((!fz) ? 1ULL : 0ULL);
L_5418f0:;
  x[28] = (uint32_t)((uint32_t)x[8]);
  goto L_5418fc;
L_5418f8:;
  x[27] = (uint32_t)(0ULL);
L_5418fc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (1900))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (fz) goto L_541ab8;
  x[11] = (uint32_t)((uint32_t)x[27] | (uint32_t)x[11]);
  if ((uint32_t)x[11] == 0) goto L_541ab8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[11] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_541948;
  x[12] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1760))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2016))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[28]));
  x[11] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
L_541948:;
  x[9] = (uint32_t)(0xcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (1904))), &t, 4); }
  if (!fz) goto L_541a8c;
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_541a8c;
  x[9] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)(0x180ULL);
  x[24] = (uint32_t)(0x1b2fULL);
  x[0] = sp + (64);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[22] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2128))), 1); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[22] << 1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (66))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (-1920));
  x[10] = (uint32_t)((uint32_t)x[10] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (64))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[24] << 0))), 1); x[8] = (uint64_t)t; }
  x[1] = sp + (56);
  x[2] = sp + (52);
  x[3] = sp + (48);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[8] = (uint32_t)(0xffffffffffff9c00ULL);
  x[9] = (uint32_t)(0x851fULL);
  x[11] = (uint32_t)((uint32_t)x[23] & 0xfffffff0ULL);
  x[12] = (uint32_t)(0xeULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[22] << 8));
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (56))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] | 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[11] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[10] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[25] + (1908))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[8] << 1));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (58))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 4);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x1ffeULL);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-984));
  x[11] = (uint32_t)(0x400ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6854))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[21]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[24] << 0))), 1); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[11] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[12] - (uint64_t)((int32_t)(uint32_t)x[11] >> 10));
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (1912))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffcULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] >> 10));
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_541a94;
L_541a8c:;
  x[9] = (uint32_t)(0x28ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (1908))), &t, 2); }
L_541a94:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (1912))), &t, 2); }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (1900))), &t, 4); }
  if (fz) goto L_541db0;
L_541aa8:;
  x[9] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[8] + (6644))), &t, 2); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (6816))), &t, 8); }
L_541ab8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_541d74;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_541ad8;
  x[10] = 0ULL;
  x[11] = (uint32_t)(0ULL);
  goto L_541b20;
L_541ad8:;
  x[10] = x[9] & 0xfffffffffffffffeULL;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[13] = x[8] + (1768);
  x[14] = x[10];
L_541aec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[13] + (-8))) + 0), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[13] + (-8))) + 8), 8); x[16] = (uint64_t)t; }
  x[13] = x[13] + (16);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (2016))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (2016))), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  if (!fz) goto L_541aec;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  if (fz) goto L_541b40;
L_541b20:;
  x[12] = x[8] + (1760);
L_541b24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[10] << 3))), 8); x[13] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (2016))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_541b24;
L_541b40:;
  if ((uint32_t)x[11] == 0) goto L_541d74;
  if ((uint32_t)x[27] == 0) goto L_541b70;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b37ULL);
  x[10] = (uint32_t)(0x54ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_541b70:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc5277cUL)), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (1904))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (54));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5277cUL)), &t, 4); }
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fn != fv)) goto L_541b90;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (1904))), &t, 4); }
L_541b90:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[22] = (uint32_t)(0x1b2fULL);
  x[0] = sp + (64);
  x[1] = sp + (56);
  x[9] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)(0x180ULL);
  x[2] = sp + (52);
  x[3] = sp + (48);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2128))), 1); x[23] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[24] << 1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (66))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (-1920));
  x[10] = (uint32_t)((uint32_t)x[10] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (64))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[8] = (uint32_t)(0xffffffffffff9c00ULL);
  x[9] = (uint32_t)(0x851fULL);
  x[10] = (uint32_t)((uint32_t)x[27] & 0xfffffff0ULL);
  x[11] = (uint32_t)(0xeULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[24] << 8));
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (1904))), 4); x[12] = (uint64_t)t; }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] | 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[11] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[8] << 1));
  x[11] = (uint32_t)(0x1c7ULL);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[12]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1916))), 4); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 4);
  x[13] = x[13] & 0xfffULL;
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ffeULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (x[13] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[9] = (uint32_t)((uint32_t)x[8] + (-984));
  x[10] = (uint32_t)(0x400ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)(((uint32_t)x[12] >> 21) & 0x3ffULL);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[23]);
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (58))), 2); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffffcULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6854))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] - ((uint32_t)x[14] >> 10));
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (56))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (1908))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 1); x[16] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[14]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[13] = (uint32_t)(0xffffULL);
  x[15] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (1912))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[16] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] - ((uint32_t)x[10] >> 10));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (116))), 1); x[16] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[20] = (uint32_t)((uint32_t)x[14] + (uint64_t)((int32_t)(uint32_t)x[15] >> 16));
  x[21] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[11] >> 16));
  if ((uint32_t)x[16] == 0) goto L_541de4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_541d5c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[23]), &t, 8); }
L_541d5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2258))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (88))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[22] + (92))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[22] + (92))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (100))), &t, 4); }
  goto L_541d7c;
L_541d74:;
  x[9] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6644))), &t, 2); }
L_541d7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[19] = (uint64_t)t; }
L_541d80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_541e80;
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
L_541db0:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_541d7c;
  x[28] = 0ULL;
  x[10] = x[8] + (1760);
L_541dc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[28] << 3))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (2016))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_541aa8;
  x[28] = x[28] + (1);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_541dc4;
  goto L_541d7c;
L_541de4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2258))), 1); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  if ((uint32_t)x[19] == 0) goto L_541e1c;
L_541e0c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[19] = (uint64_t)r; }
  x[19] = (uint32_t)x[19];
  x[8] = x[8] + x[9];
  if (!fz) goto L_541e0c;
L_541e1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[19] = (uint64_t)t; }
  if ((uint32_t)x[19] == 0) goto L_541d7c;
  x[22] = x[8] + (20);
  x[23] = (uint32_t)(0x18ULL);
  x[24] = (uint32_t)(0xeULL);
L_541e30:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  x[7] = (uint32_t)(0x8080ULL);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x8ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[5] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[23]);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[19] = (uint64_t)r; }
  x[19] = (uint32_t)x[19];
  x[22] = x[22] + x[8];
  if (!fz) goto L_541e30;
  goto L_541d7c;
L_541e74:;
  x[27] = (uint32_t)(0x1ULL);
  x[28] = (uint32_t)((uint32_t)x[10]);
  goto L_5418fc;
L_541e80:;
  abort();
  x[19] = x[0];
  x[0] = x[22];
  goto L_541ea0;
L_541ea0:;
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5413e0(0x5413e0UL, (void *)&asm_5413e0);
