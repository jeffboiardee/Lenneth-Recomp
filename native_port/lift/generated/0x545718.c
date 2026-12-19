#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13MapChangeInitEv @ 0x445718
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

static lift_x01 asm_445718(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  sp = sp + (-672);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2b1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44578c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4457b8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x83ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445800;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44595c;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xa8c2f2UL)), 2); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa8c2f0UL);
  if ((uint32_t)x[9] != 0) goto L_44584c;
  goto L_44595c;
L_44578c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2daULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4457dc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2b2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445814;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2c9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44595c;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xa8c2d2UL)), 2); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa8c2d0UL);
  if ((uint32_t)x[9] != 0) goto L_44584c;
  goto L_44595c;
L_4457b8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445828;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x24bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44595c;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xa8c2c2UL)), 2); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa8c2c0UL);
  if ((uint32_t)x[9] != 0) goto L_44584c;
  goto L_44595c;
L_4457dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2dbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_44583c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3c4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44595c;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xa8c312UL)), 2); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa8c310UL);
  if ((uint32_t)x[9] != 0) goto L_44584c;
  goto L_44595c;
L_445800:;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xa8c322UL)), 2); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa8c320UL);
  if ((uint32_t)x[9] != 0) goto L_44584c;
  goto L_44595c;
L_445814:;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xa8c302UL)), 2); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa8c300UL);
  if ((uint32_t)x[9] != 0) goto L_44584c;
  goto L_44595c;
L_445828:;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xa8c2e2UL)), 2); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa8c2e0UL);
  if ((uint32_t)x[9] != 0) goto L_44584c;
  goto L_44595c;
L_44583c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xa8c2b2UL)), 2); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa8c2b0UL);
  if ((uint32_t)x[9] == 0) goto L_44595c;
L_44584c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c70UL)), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  goto L_445874;
L_445860:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = x[10] + (16);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_44595c;
L_445874:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445860;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[14] = (uint64_t)t; }
  goto L_4458a0;
L_44588c:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 4); x[12] = (uint64_t)(int64_t)t; }
  x[13] = x[13] + x[12];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445860;
L_4458a0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_44588c;
  x[12] = x[13] + (24);
L_4458b0:;
  if ((uint32_t)x[14] == 0) goto L_4458cc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (20))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  x[12] = x[12] + (36);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4458b0;
  goto L_44588c;
L_4458cc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (-16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (-12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[14]));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (-14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (14))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (-10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (-8))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (-4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[12]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[12] + (4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[15] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (8))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (14))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (12))), &t, 4); }
  if (!fz) goto L_445860;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[12] + (18))), &t, 2); }
  goto L_445860;
L_44595c:;
  x[0] = sp + (336);
  x[1] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ed524UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu16OffScreenRectGetEP8PS1_RECTS1_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfff4ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_445998;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4459b0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4459b4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x39ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4459b0;
  goto L_4459d0;
L_445998:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x11eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4459b4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xbbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4459b4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4459d0;
L_4459b0:;
  x[9] = (uint32_t)(0xfff6ULL);
L_4459b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (340))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (336);
  x[1] = sp + (16);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (340))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ed318UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu16OffScreenRectSetEPK8PS1_RECTS2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
L_4459d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5540UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4c10UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x3cULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac09d0UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4de0UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4140UL)), 8); x[14] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff68UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xffffULL);
  x[15] = (uint32_t)(0xffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d90UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3ba0UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[14]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4e98UL)), 8); x[14] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[10]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ab0UL)), 8); x[10] = (uint64_t)t; }
  x[15] = (uint32_t)(0x10000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(x[10]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0e28UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39e8UL)), 8); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3ea8UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[12]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2980UL)), 8); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[13]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2498UL)), 8); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[11]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4138UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[14]), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2de0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[15]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1000UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2128UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[26] = (uint64_t)t; }
  x[14] = (uint32_t)(0x1223ULL);
  x[15] = (uint32_t)(0x5d3ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[11]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[14] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[20] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)(x[10]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[11] = (uint64_t)t; }
  x[16] = (uint32_t)(0xdc4fULL);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | 0xfef80000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[16]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[26]), &t, 4); }
  x[10] = (uint32_t)(0x37dfULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xf67f0000ULL);
  x[10] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[20]), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[9] & 0xfffff9ffULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[12]), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[25]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1476))), 2); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 5) & 1) != 0) goto L_445b2c;
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffeULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (1476))), &t, 2); }
L_445b2c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1478))), 1); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[19] = (uint64_t)t; }
  if (fz) goto L_445ba8;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[8] + (1468);
  if (fz) goto L_445b58;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445f60;
L_445b58:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (3174))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05d0UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  if (!fz) goto L_445ba8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39d8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46bb6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SearchActionBufferEPFvP10ACTIONDATAE
  if (x[0] == 0) goto L_445ba8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445ba8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (102))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_445ba8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1226ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (102))), &t, 1); }
L_445ba8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1478))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445bd0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1476))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 10) & 0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
L_445bd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39d8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46bb6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SearchActionBufferEPFvP10ACTIONDATAE
  if (x[0] == 0) goto L_445bf8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445bf8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
L_445bf8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1464))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_445c08;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4641e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field22SetBattleDataFirstReadEv
L_445c08:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44c468UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16HeroineCodeSetupEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2098UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39b8UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3678UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac24a0UL)), 8); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0x7fffULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] != 0) goto L_445c5c;
  goto L_445c44;
L_445c40:;
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (252))), &t, 2); }
L_445c44:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[19] + (280);
  if (fz) goto L_445d2c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_445c44;
L_445c5c:;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445c44;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (199))), 1); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] != 0) goto L_445c44;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_445cac;
  x[16] = 0ULL;
  x[17] = x[13] + (8);
L_445c7c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445c98;
  x[16] = x[16] + (1);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[17] + (16);
  if (!fc) goto L_445c7c;
L_445c98:;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445cb8;
L_445ca0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[15] = (uint64_t)t; }
  if (x[15] != 0) goto L_445d04;
  goto L_445c44;
L_445cac:;
  x[16] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445ca0;
L_445cb8:;
  x[15] = (uint32_t)((uint32_t)x[16]);
  x[15] = x[15] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[15] << 0))), 8); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[16] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[19] + (216))), &t, 8); }
  x[16] = x[15] + (x[16] << 3);
  { int32_t t = 0; memcpy(&t, (const void *)((x[16] + (8))), 4); x[17] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (260))), 1); x[16] = (uint64_t)t; }
  x[15] = x[15] + x[17];
  if ((uint32_t)x[16] == 0) goto L_445cf8;
  x[17] = (uint32_t)(0ULL);
L_445ce4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[0] = (uint64_t)(int64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[15] + x[0];
  if (!fc) goto L_445ce4;
L_445cf8:;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[19] + (208))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[15] = (uint64_t)t; }
  if (x[15] == 0) goto L_445c44;
L_445d04:;
  x[16] = 0ULL;
  x[17] = x[12];
L_445d0c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445c40;
  x[16] = x[16] + (1);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[17] + (48);
  if (!fc) goto L_445d0c;
  goto L_445c44;
L_445d2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (128))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_445d3c;
L_445d38:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_445d3c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a74acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16RealTimeVRAMInitEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c98UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d70UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d20UL)), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[19]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac01c0UL)), 8); x[20] = (uint64_t)t; }
  goto L_445d8c;
L_445d7c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x90ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + (320);
  if (fz) goto L_445da0;
L_445d8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445d7c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (26))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_445d7c;
L_445da0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_445db8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x90ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445dd8;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[0]), &t, 8); }
  goto L_445dd8;
L_445db8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x90ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445dc8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_445dd8;
L_445dc8:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 4); }
L_445dd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  goto L_445df4;
L_445de4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x90ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + (320);
  if (fz) goto L_445e0c;
L_445df4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445de4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (26))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445de4;
L_445e0c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 6) & 1) != 0) goto L_445e24;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x90ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_445e50;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[0]), &t, 8); }
  goto L_445e50;
L_445e24:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x90ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_445e34;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_445e50;
L_445e34:;
  x[8] = (uint32_t)(0x101ULL);
  x[9] = (uint32_t)(0x800ULL);
  x[10] = (uint32_t)(0x3000ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 4); }
L_445e50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfca8UL)), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_445ec8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac12b8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0488UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac51f0UL)), 8); x[27] = (uint64_t)t; }
  x[21] = 0ULL;
  x[28] = (uint32_t)(0x2ULL);
  x[24] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] != 0) goto L_445ea4;
L_445e8c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (1);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_445ec8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_445e8c;
L_445ea4:;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[21] << 3))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[21] << 2))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 4); }
  goto L_445e8c;
L_445ec8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_446198;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[8] + (6);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  if (!fz) goto L_445f44;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[12] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[13] = (uint64_t)(int64_t)t; }
  x[14] = (uint32_t)(0x6667ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (262))), 1); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x66660000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (344))), 4); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[13] * x[14];
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  x[13] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 33);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  if (!fz) goto L_446050;
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12]);
  goto L_446054;
L_445f44:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (344))), 4); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  goto L_446054;
L_445f60:;
  x[14] = (uint32_t)(0x3615ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0xe67f0000ULL);
  x[13] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[14]);
  x[14] = (uint32_t)(0xdc47ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0xc0f80000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[20]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902d38UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00e8UL)), 8); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[26]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1598UL)), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0xf9fdULL);
  x[15] = (uint32_t)(0xfdedULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[15]);
  x[13] = x[12] + (3179);
  x[15] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[25]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (1476))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (1464))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (1282))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[12]), &t, 8); }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[12] + (3177))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)(x[13]), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[14]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[11]), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (624))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (624))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (592))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (592))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (560))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (560))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (528))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (528))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (496))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (496))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (464))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (464))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (432))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (432))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (400))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (400))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (368))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (368))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (336))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (336))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (304))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (304))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (272))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (272))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (240))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (240))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (208))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (208))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (176))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (176))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (144))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (144))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (112))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (112))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (80))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11b0UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46bb6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SearchActionBufferEPFvP10ACTIONDATAE
  if (x[0] == 0) goto L_4461cc;
  x[1] = x[0];
  x[0] = sp + (336);
  x[2] = (uint32_t)(0x140ULL);
  x[20] = sp + (336);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_4461d0;
L_446050:;
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
L_446054:;
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  x[11] = (uint32_t)(0x43800000ULL);
  x[12] = (uint32_t)(0x48ULL);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[2] = (u128)(uint64_t)((uint32_t)x[11]);
  x[9] = x[9] + x[10] * x[12];
  v[1] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  x[10] = x[9];
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[10] + (32)), &t, 4); }
  x[10] = x[10] + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (348))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[3] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[9] + (36)), &t, 4); }
  x[9] = x[9] + (36);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (396))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4460bc;
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(x[10]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  v[1] = v[2];
L_4460bc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (398))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4460dc;
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(x[9]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  v[0] = v[2];
L_4460dc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (400))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[8] << 8);
  x[14] = (uint32_t)((uint32_t)x[12] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_446114;
  x[8] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[10]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
L_446114:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (402))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] << 8);
  x[12] = (uint32_t)((uint32_t)x[10] << 8);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_446150;
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[9]), &t, 4); }
L_446150:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2920UL)), 8); x[0] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = (uint32_t)(0x1000ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[0]), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6258UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte14SetColorMatrixEPKNS_6MATRIXE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5050UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xf000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xf4000000ULL);
  x[10] = (uint32_t)(0xf800ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4))), &t, 2); }
L_446198:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4462b8;
  sp = sp + (672);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_4461cc:;
  x[20] = 0ULL;
L_4461d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39d8UL)), 8); x[19] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46bb6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SearchActionBufferEPFvP10ACTIONDATAE
  if (x[0] == 0) goto L_446220;
  x[1] = x[0];
  x[0] = sp + (16);
  x[2] = (uint32_t)(0x140ULL);
  x[21] = sp + (16);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b7f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16ActionBufferInitEv
  if (x[20] == 0) goto L_44622c;
L_446200:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_44622c;
  x[2] = (uint32_t)(0x140ULL);
  x[1] = x[20];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] != 0) goto L_446234;
  goto L_44627c;
L_446220:;
  x[21] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b7f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field16ActionBufferInitEv
  if (x[20] != 0) goto L_446200;
L_44622c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_44627c;
L_446234:;
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[0]), &t, 8); }
  if (x[21] == 0) goto L_44625c;
  x[2] = (uint32_t)(0x140ULL);
  x[0] = x[20];
  x[1] = x[21];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[20] = x[20] + (16);
  x[8] = (uint32_t)(0x2ULL);
  goto L_446278;
L_44625c:;
  x[8] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20] + (16)), &t, 8); }
  x[20] = x[20] + (16);
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (-8))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (84))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (64))), &t, 2); }
L_446278:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (82))), &t, 2); }
L_44627c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x6900ULL);
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44c358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12HeroineSetupEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (128))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) == 0) goto L_445d3c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1010UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_445d38;
  goto L_445d3c;
L_4462b8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_445718(0x445718UL, (void *)&asm_445718);
