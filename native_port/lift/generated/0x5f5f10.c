#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z29TargetCursolControlSmartPhonePm @ 0x4f5f10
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

static lift_x01 asm_4f5f10(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b37ULL);
  x[10] = (uint32_t)(0x19c8ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = x[8] + x[10];
  if ((uint32_t)x[9] == 0) goto L_4f5f64;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (367))), &t, 1); }
L_4f5f64:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f5fd8;
L_4f5f70:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520c0UL)), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1040UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc520c0UL)), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[11] = (uint64_t)t; }
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((uint32_t)x[11] != 0) goto L_4f67e0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6598))), 2); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_4f67e0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f67e0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[10]);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4f67e0;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f600c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f61ac;
  x[11] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  goto L_4f61f4;
L_4f5fd8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f67e0;
  x[11] = 0ULL;
  x[12] = x[8] + (1760);
L_4f5fec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 3))), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (2016))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4f61a4;
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f5fec;
  goto L_4f67e0;
L_4f600c:;
  x[12] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f621c;
L_4f6018:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (192))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4f605c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[9]), &t, 8); }
L_4f605c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (2384))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f6228;
  x[28] = 0ULL;
  x[19] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0x270fULL);
  x[9] = (uint32_t)(0xffffULL);
  x[26] = (uint32_t)(0xffffULL);
  x[21] = (uint32_t)(0xffffULL);
  x[27] = (uint32_t)(0xffffULL);
  x[25] = (uint32_t)(0x270fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  goto L_4f6150;
L_4f60a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[8]), &t, 8); }
L_4f60ac:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (2384))), 4); x[8] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  x[8] = x[20] + (x[8] << 2);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2388))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (2384))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[12] = sp + (40);
  x[8] = x[20] + (x[8] << 2);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2420))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2384))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2384))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[12] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[19] << 2))), &t, 4); }
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[8]));
  x[27] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[27] : (uint64_t)((uint32_t)x[28]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[8]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[22]);
  x[21] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[28]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[10]));
  x[26] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[28]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[22] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[28]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
L_4f6134:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[8] = (uint64_t)t; }
  x[28] = x[28] + (1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4f6240;
L_4f6150:;
  x[8] = x[8] + (x[28] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[20] = (uint64_t)t; }
  x[3] = sp + (32);
  x[4] = sp + (28);
  x[5] = sp + (36);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (244))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (252))), 2); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint32_t)((uint32_t)x[8] + (540));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2016))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4f6134;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4f60ac;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  goto L_4f60a0;
L_4f61a4:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6644))), &t, 2); }
  goto L_4f5f70;
L_4f61ac:;
  x[11] = x[10] & 0xfffffffffffffffeULL;
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[14] = x[8] + (1768);
  x[15] = x[11];
L_4f61c0:;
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
  if (!fz) goto L_4f61c0;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  if (fz) goto L_4f6214;
L_4f61f4:;
  x[13] = x[8] + (1760);
L_4f61f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[11] << 3))), 8); x[14] = (uint64_t)t; }
  x[11] = x[11] + (1);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2016))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f61f8;
L_4f6214:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f6018;
L_4f621c:;
  x[9] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6644))), &t, 2); }
  goto L_4f67e0;
L_4f6228:;
  x[9] = (uint32_t)(0xffffULL);
  x[19] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0xffffULL);
  x[21] = (uint32_t)(0xffffULL);
  x[26] = (uint32_t)(0xffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
L_4f6240:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[28] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4f6274;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
L_4f6274:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327cf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager20IsChangeTargetButtonEv
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4f62a4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f62cc;
  x[8] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fn == fv)) goto L_4f6364;
  goto L_4f638c;
L_4f62a4:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  if ((((uint32_t)x[22] >> 13) & 1) != 0) goto L_4f62ec;
  if ((((uint32_t)x[22] >> 15) & 1) != 0) goto L_4f62fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  if ((((uint32_t)x[22] >> 12) & 1) != 0) goto L_4f6330;
  if ((((uint32_t)x[22] >> 14) & 1) != 0) goto L_4f6394;
  x[20] = (uint32_t)(0ULL);
  goto L_4f63b4;
L_4f62cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_4f6314;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4f6364;
  goto L_4f638c;
L_4f62ec:;
  x[10] = (uint32_t)((uint32_t)x[28] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[21] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f6308;
  goto L_4f63ac;
L_4f62fc:;
  x[10] = (uint32_t)((uint32_t)x[28] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[27] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f63ac;
L_4f6308:;
  x[20] = (uint32_t)(0x1ULL);
  x[28] = (uint32_t)((uint32_t)x[9]);
  goto L_4f63b4;
L_4f6314:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f634c;
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4f6364;
  goto L_4f638c;
L_4f6330:;
  x[11] = (uint32_t)((uint32_t)x[28] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[26] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)(0x1ULL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_4f6844;
  x[28] = (uint32_t)((uint32_t)x[8]);
  goto L_4f63b8;
L_4f634c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f638c;
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f638c;
L_4f6364:;
  x[8] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)(((uint32_t)x[19]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[19]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10] * (uint32_t)x[19]);
  x[10] = sp + (40);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[28] = (uint32_t)((uint32_t)x[8]);
  goto L_4f63b8;
L_4f638c:;
  x[20] = (uint32_t)(0ULL);
  goto L_4f63b8;
L_4f6394:;
  x[11] = (uint32_t)((uint32_t)x[28] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f63ac;
  x[20] = (uint32_t)(0x1ULL);
  x[28] = (uint32_t)((uint32_t)x[10]);
  goto L_4f63b4;
L_4f63ac:;
  x[20] = (uint32_t)(0x1ULL);
  x[28] = (uint32_t)((uint32_t)x[8]);
L_4f63b4:;
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_4f63b8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (192))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (fz) goto L_4f64ac;
  x[11] = (uint32_t)((uint32_t)x[20] | (uint32_t)x[11]);
  if ((uint32_t)x[11] == 0) goto L_4f64ac;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[11] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_4f6404;
  x[12] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1760))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2016))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[28]));
  x[11] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
L_4f6404:;
  x[9] = (uint32_t)(0xcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (196))), &t, 4); }
  if (!fz) goto L_4f646c;
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_4f646c;
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2128))), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[0] = (uint64_t)t; }
  x[5] = sp + (36);
  x[4] = (uint64_t)&LIFT_DATA_AT(0xc520ccUL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc520ccUL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0xc520c8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[8] >> 10));
  goto L_4f6478;
L_4f646c:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc520c8UL)), &t, 2); }
  x[8] = (uint32_t)(0x28ULL);
L_4f6478:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc520ccUL)), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (192))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (fz) goto L_4f6810;
L_4f649c:;
  x[9] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[8] + (6644))), &t, 2); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (6816))), &t, 8); }
L_4f64ac:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f67d4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f64cc;
  x[10] = 0ULL;
  x[11] = (uint32_t)(0ULL);
  goto L_4f6514;
L_4f64cc:;
  x[10] = x[9] & 0xfffffffffffffffeULL;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[13] = x[8] + (1768);
  x[14] = x[10];
L_4f64e0:;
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
  if (!fz) goto L_4f64e0;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  if (fz) goto L_4f6534;
L_4f6514:;
  x[12] = x[8] + (1760);
L_4f6518:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[10] << 3))), 8); x[13] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (2016))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f6518;
L_4f6534:;
  if ((uint32_t)x[11] == 0) goto L_4f67d4;
  if ((uint32_t)x[20] == 0) goto L_4f6548;
  x[9] = (uint32_t)(0x1b37ULL);
  x[10] = (uint32_t)(0x54ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_4f6548:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520d0UL)), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (196))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (54));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc520d0UL)), &t, 4); }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fn != fv)) goto L_4f6568;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (196))), &t, 4); }
L_4f6568:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6644))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[24] = (uint64_t)t; }
  x[5] = sp + (36);
  x[3] = (uint64_t)&LIFT_DATA_AT(0xc520d4UL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (2128))), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (254))), 2); x[0] = (uint64_t)t; }
  x[4] = (uint64_t)&LIFT_DATA_AT(0xc520d8UL);
  x[28] = x[23];
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc520d4UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc520d8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (1996))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (116))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[8] >> 10));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 2); }
  if ((uint32_t)x[11] == 0) goto L_4f67dc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (196))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1c7ULL);
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520d0UL)), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[22] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520ccUL)), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520c8UL)), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] & 0xfffULL;
  x[23] = (uint32_t)(0xffffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (x[8] << 1))), 2); x[25] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[21] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[23]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[23]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  if (x[21] != 0) goto L_4f6680;
  x[0] = (uint32_t)(0xa68ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (24))), &t, 4); }
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[8]), &t, 8); }
L_4f6680:;
  x[8] = (uint32_t)(((uint32_t)x[25] >> 21) & 0x3ffULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (2258))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int64_t)(uint32_t)x[8] >> 10));
  x[9] = (uint32_t)((uint32_t)x[27] + (uint64_t)((int64_t)(uint32_t)x[26] >> 16));
  x[11] = (uint32_t)(0x1ULL);
  x[24] = (uint32_t)(0x6e0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int64_t)(uint32_t)x[12] >> 16));
  x[26] = (uint32_t)(0x1c7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (88))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[21] + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[21] + (96))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (92))), &t, 4); }
  goto L_4f66d0;
L_4f66b8:;
  x[8] = x[21] + x[24];
  x[24] = x[24] + (8);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x700ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[8] + (564))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[8] + (568))), &t, 4); }
  if (fz) goto L_4f67dc;
L_4f66d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[24] << 0))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_4f679c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2128))), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[0] = (uint64_t)t; }
  x[5] = sp + (36);
  x[3] = x[19];
  x[4] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (196))), 4); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520c8UL)), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[11]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[26]);
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520d0UL)), 4); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[8] >> 10));
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[23]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[13]));
  x[27] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int64_t)(uint32_t)x[10] >> 16));
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520ccUL)), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = x[9] & 0xfffULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[11] = (uint32_t)(((uint32_t)x[9] >> 21) & 0x3ffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[23]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int64_t)(uint32_t)x[10] >> 16));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[25] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int64_t)(uint32_t)x[9] >> 10));
  goto L_4f67a4;
L_4f679c:;
  x[27] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
L_4f67a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_4f66b8;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[8]), &t, 8); }
  goto L_4f66b8;
L_4f67d4:;
  x[9] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6644))), &t, 2); }
L_4f67dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[19] = (uint64_t)t; }
L_4f67e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f684c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_4f6810:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f67dc;
  x[28] = 0ULL;
  x[10] = x[8] + (1760);
L_4f6824:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[28] << 3))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (2016))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4f649c;
  x[28] = x[28] + (1);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f6824;
  goto L_4f67dc;
L_4f6844:;
  x[28] = (uint32_t)((uint32_t)x[10]);
  goto L_4f63b8;
L_4f684c:;
  abort();
  goto L_4f685c;
L_4f685c:;
  x[19] = x[0];
  x[0] = x[21];
  goto L_4f6870;
L_4f6870:;
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4f5f10(0x4f5f10UL, (void *)&asm_4f5f10);
