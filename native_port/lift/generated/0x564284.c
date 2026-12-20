#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field12InTheSeaWaveEP10ACTIONDATA @ 0x464284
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

static lift_x01 asm_464284(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x8080ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x2c800000ULL);
  x[10] = (uint32_t)(0x7e00ULL);
  x[11] = (uint32_t)(0x95ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  x[20] = x[0];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (26))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  x[27] = x[0] + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[23] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[25] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[21] = (uint64_t)t; }
  x[28] = 0ULL;
  x[22] = x[0] + (116);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (8))), &t, 8); }
L_46430c:;
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 1));
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 41)) >> 52));
  x[19] = x[22] + x[28];
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 1));
  x[28] = x[28] + (4);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 40)) >> 52));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[21] + (256));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2))), &t, 2); }
  if (!fz) goto L_46430c;
  x[8] = (uint32_t)(0x48ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[9] = (uint64_t)t; }
  x[8] = x[23] + x[25] * x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[19] = (uint64_t)t; }
  x[25] = x[8] + (460);
  x[26] = x[8] + (456);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (x[28] << 0))), &t, 4); }
  x[5] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[23] = (uint64_t)t; }
  x[6] = (uint32_t)(0x600ULL);
  x[7] = (uint32_t)(0x300ULL);
  x[21] = (uint32_t)(0x10ULL);
  x[10] = (uint32_t)(0x514ULL);
  x[12] = (uint32_t)(0x5ULL);
  x[13] = (uint32_t)(0x120ULL);
  x[14] = (uint32_t)(0x110ULL);
  x[0] = x[27];
  x[1] = x[27];
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (56))), &t, 8); }
  goto L_46441c;
L_4643b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[1] = (uint64_t)t; }
  x[0] = x[6];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)(0x5ULL);
  x[13] = (uint32_t)(0x120ULL);
  x[14] = (uint32_t)(0x110ULL);
L_4643e0:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[15]);
  x[9] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x120ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  x[21] = (uint32_t)((uint32_t)x[9] + (-1));
  x[8] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x110ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[8] + (-32));
  x[8] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)((uint32_t)x[14]));
  x[10] = (uint32_t)((uint32_t)x[10] + (200));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((uint32_t)x[8] + (-16));
  if (fc) goto L_4646e8;
L_46441c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  x[28] = (uint32_t)((uint32_t)x[5] + (-8));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[9] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[28]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4643e0;
  x[8] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4643e0;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((sp + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (24))) + 4), &t, 4); }
  x[27] = 0ULL;
  x[21] = (uint32_t)((uint32_t)x[15]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((sp + (68))), &t, 4); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((sp + (72))), &t, 8); }
L_464468:;
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[24] = (uint32_t)((uint32_t)x[7]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 20));
  x[22] = x[9] + x[27];
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[24]);
  x[27] = x[27] + (4);
  x[7] = (uint32_t)((uint32_t)x[24]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 20));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[21] + (256));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2))), &t, 2); }
  if (!fz) goto L_464468;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0x6fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (x[27] << 0))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[21]);
  x[27] = (uint32_t)(0x80ULL);
  x[30] = (uint32_t)(0x7fULL);
  goto L_464504;
L_4644ec:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  x[11] = x[11] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + (4);
  if (fz) goto L_4643b0;
L_464504:;
  x[14] = (uint32_t)((uint32_t)x[9] & 0x80ULL);
  x[13] = (uint32_t)((uint32_t)x[9] & 0x70ULL);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[5]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x6fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[21]);
  x[15] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[24]));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[16] : (uint64_t)(~0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) {
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 0; fc = 1; fv = 0; }
  x[15] = (uint32_t)((uint32_t)x[15] + (16));
  x[16] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[30] : (uint64_t)((uint32_t)x[17]));
  x[17] = (uint32_t)(0xfffffffffffffd00ULL);
  goto L_464544;
L_46453c:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x100ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[17] = (uint32_t)x[17];
  if (fz) goto L_4644ec;
L_464544:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[0] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[17]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (u128)t; }
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + (760));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + (-8));
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + (776));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_46453c;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x8ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46453c;
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[0] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[17]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (u128)t; }
  x[4] = (uint32_t)(0xa00ULL);
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + (760));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (u128)t; }
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + (776));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  x[0] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[0]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  x[0] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[0]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  x[0] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[0]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (16))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[0]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[20] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[20] + (33))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[0] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[0]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[3] = x[0];
  { int32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[0] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  x[0] = x[23] + x[0] * x[4];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (976))), 8); x[0] = (uint64_t)t; }
  x[0] = (x[0] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[1]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[3]), 4); x[0] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[0] = x[23] + x[0] * x[4];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (976))), 8); x[2] = (uint64_t)t; }
  x[3] = x[1] + (48);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(x[19]), &t, 8); }
  x[1] = (x[1] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[0] + (976))), &t, 8); }
  goto L_46453c;
L_4646e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (32));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (16))), &t, 4); }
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
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_464284(0x464284UL, (void *)&asm_464284);
