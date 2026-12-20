#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp16MagicStudyScrollEP10ACTIONDATA @ 0x41a52c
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

static lift_x01 asm_41a52c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_41a578;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 2); }
L_41a578:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5800UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac44d0UL)), 8); x[28] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_41a83c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41a83c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41a604;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48be4UL)), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48be0UL)), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xecULL);
  x[25] = x[28];
  x[8] = x[8] + x[9] * x[11];
  x[8] = x[8] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-76))), 1); x[28] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  goto L_41a62c;
L_41a604:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[25] = x[28];
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bd4UL)), 2); x[28] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x88ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[22] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
L_41a62c:;
  x[9] = (uint32_t)(0x1837ULL);
  x[8] = (uint32_t)(0x1c00000ULL);
  x[24] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[9]);
  x[0] = sp;
  x[4] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[0]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1292))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_41a748;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_41a748;
  x[8] = (uint32_t)((uint32_t)x[20] >> 16);
  x[23] = (uint32_t)((uint32_t)x[8] + (16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d38UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (35))), &t, 1); }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 4) & 0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (34))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[27]), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_41a6f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2248))), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0xdcULL);
  x[8] = (uint32_t)(0x20ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[23]);
  x[10] = (uint32_t)(0x1d0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (30))), &t, 2); }
  goto L_41a730;
L_41a6f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2248))), 8); v[0] = (u128)t; }
  x[11] = (uint32_t)(0xdcULL);
  x[10] = (uint32_t)(0x20ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[23]);
  x[12] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffefULL);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[27]), &t, 4); }
L_41a730:;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[23] = (uint64_t)t; }
L_41a748:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_41a780;
  x[28] = x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_41a83c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c08UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x90ULL);
  x[2] = (uint32_t)(0x59ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  goto L_41a83c;
L_41a780:;
  x[10] = (uint32_t)(0xccULL);
  x[8] = (uint32_t)(0x800ULL);
  x[9] = (uint32_t)(0x20ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[20] >> 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  x[8] = (uint32_t)(0x176fULL);
  x[20] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[20] + (2));
  x[0] = sp;
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (4))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  x[8] = (uint32_t)((uint32_t)x[20] + (16));
  x[9] = (uint32_t)(0x1c0ULL);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (18))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] >> 16);
  x[10] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  x[9] = (uint32_t)((uint32_t)x[9] + (-8));
  x[0] = sp;
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (18))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40543cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17ExplanationBoxOutP14windowdata_tag
  x[28] = x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[20] = (uint64_t)t; }
L_41a83c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1578UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[22] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[11] + x[9];
  if (fz) goto L_41a874;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[22] << 0))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x52ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x42a24cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp16CChangeCharacterEii
L_41a874:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_41a8f0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41a8ec;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[9] = (uint64_t)t; }
  x[11] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[20] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-136));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_41a920;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1290))), 2); x[11] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_41aa24;
L_41a8b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac14b8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x87ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
L_41a8dc:;
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  goto L_41a8f0;
L_41a8ec:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
L_41a8f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41afa4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_41a920:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41a9bc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1288))), 2); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_41aa3c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48be4UL)), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bd4UL)), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48be0UL)), 1); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0xecULL);
  x[10] = x[8] + x[10] * x[12];
  x[12] = (uint32_t)((uint32_t)x[11] + (-1));
  x[8] = x[10] + (-236);
  x[13] = x[8] + x[9];
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (160))), &t, 1); }
  if (!fc) goto L_41a994;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-20))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41a994;
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (216))), &t, 1); }
L_41a994:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41afa8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp23SetMagicStudyPartyAgainEP10ACTIONDATA
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48be8UL)), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xfffffffffffffff2ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (26))), &t, 2); }
  goto L_41a8f0;
L_41a9bc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41a9f4;
  x[10] = (uint32_t)((uint32_t)x[9] + (-32));
  x[11] = (uint32_t)((uint32_t)x[9] + (32));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x20ULL);
  x[11] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (16))), &t, 2); }
  if ((uint32_t)x[9] != 0) goto L_41a8f0;
L_41a9f4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41abb8;
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_41ab7c;
  x[9] = (uint32_t)((uint32_t)x[9] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (26))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (26))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_41ab9c;
L_41aa1c:;
  if ((uint32_t)x[9] != 0) goto L_41a8f0;
  goto L_41aba8;
L_41aa24:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1288))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x89ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[8]);
  if (!fz) goto L_41aa88;
  if ((uint32_t)x[8] != 0) goto L_41a8b8;
  goto L_41a8f0;
L_41aa3c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1290))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_41ac28;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac14b8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48be8UL)), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(0x87ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (16))), &t, 2); }
  x[0] = (uint32_t)(0x3ULL);
  goto L_41a8dc;
L_41aa88:;
  if ((uint32_t)x[8] == 0) goto L_41a8f0;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[22] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xecULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (-76)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (-76);
  if ((uint32_t)x[9] == 0) goto L_41af60;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41acf4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41adbc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41adc4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41aef0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (5))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41af3c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41af44;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (7))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41af4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41af54;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (9))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_41af5c;
  x[8] = (uint32_t)(0x60ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[8] = (uint64_t)t; }
  x[10] = 0x11cULL;
  x[10] = (x[10] & ~0xffff0000ULL) | 0x500000ULL;
  x[10] = (x[10] & ~0xffff00000000ULL) | 0xa000000000ULL;
  x[10] = (x[10] & ~0xffff000000000000ULL) | 0x10000000000000ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9028d0UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac14b8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[9]), &t, 8); }
  x[11] = (uint32_t)(0xfe00ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[10]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[22] << 0))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48be0UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48be8UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48be4UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (16))), &t, 2); }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  goto L_41a8f0;
L_41ab7c:;
  x[9] = (uint32_t)((uint32_t)x[9] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (26))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (26))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_41aa1c;
L_41ab9c:;
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 2); }
L_41aba8:;
  x[9] = (uint32_t)(0xfeffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[27]), &t, 4); }
L_41abb8:;
  if ((((uint32_t)x[8] >> 28) & 1) != 0) goto L_41a8f0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 12) & 1) != 0) goto L_41ac4c;
L_41abc4:;
  if ((((uint32_t)x[9] >> 14) & 1) == 0) goto L_41ad64;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_41ad28;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (10))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_41ad64;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (14));
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  goto L_41ac90;
L_41ac28:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 12) & 1) != 0) goto L_41ac9c;
  if ((((uint32_t)x[8] >> 14) & 1) == 0) goto L_41a8f0;
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48be0UL)), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8] + 1));
  goto L_41acb8;
L_41ac4c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_41acfc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-14));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
L_41ac90:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (12))), &t, 2); }
  goto L_41a8f0;
L_41ac9c:;
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48be0UL)), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x9ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_41acb8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (3040))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xeULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (3040))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (80));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 2); }
  goto L_41a8f0;
L_41acf4:;
  x[9] = (uint32_t)(0x1ULL);
  goto L_41af60;
L_41acfc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_41abc4;
  x[11] = (uint32_t)(0x100ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x10000000ULL);
  x[9] = (uint32_t)(0xfff2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (8))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[27]), &t, 4); }
  goto L_41aee8;
L_41ad28:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (10))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-8));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_41ad64;
  x[11] = (uint32_t)(0x100ULL);
  x[9] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x10000000ULL);
  x[10] = (uint32_t)(0xeULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (8))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[27]), &t, 4); }
  goto L_41aee8;
L_41ad64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) == 0) goto L_41ae44;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 3) & 1) != 0) goto L_41ad80;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_41ae44;
L_41ad80:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (10))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (8));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_41adcc;
  x[8] = (uint32_t)((uint32_t)x[11] + (-8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (26))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (8))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[10] = (uint32_t)(0xfffffffffffffff2ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 2); }
  goto L_41aee8;
L_41adbc:;
  x[9] = (uint32_t)(0x2ULL);
  goto L_41af60;
L_41adc4:;
  x[9] = (uint32_t)(0x3ULL);
  goto L_41af60;
L_41adcc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_41ae44;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_41ae44;
  x[10] = (uint32_t)(~(uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_41ae44;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x7ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)(0xeULL);
  x[11] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11] * (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (12))), &t, 2); }
  goto L_41a8f0;
L_41ae44:;
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_41ae7c;
L_41ae48:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (10))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_41a8f0;
  if ((((uint32_t)x[9] >> 15) & 1) != 0) goto L_41aebc;
  if ((((uint32_t)x[9] >> 13) & 1) == 0) goto L_41a8f0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  x[10] = (uint32_t)(0xfffffffffffffd00ULL);
  x[11] = (uint32_t)((uint32_t)x[8] + (1));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8] + 1));
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  goto L_41aee0;
L_41ae7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_41ae8c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_41ae48;
L_41ae8c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_41aef8;
  x[9] = (uint32_t)((uint32_t)x[8] + (-8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (26))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[11] >> 15));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (8))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0xeULL);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8] * (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 2); }
  goto L_41aee8;
L_41aebc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)(0xffffffffffffff00ULL);
  x[11] = (uint32_t)(0x300ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
L_41aee0:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 2); }
L_41aee8:;
  x[0] = (uint32_t)(0x1ULL);
  goto L_41a8dc;
L_41aef0:;
  x[9] = (uint32_t)(0x4ULL);
  goto L_41af60;
L_41aef8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_41ae48;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0xfffffffffffffff2ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[28] + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8] * (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 2); }
  goto L_41a8f0;
L_41af3c:;
  x[9] = (uint32_t)(0x5ULL);
  goto L_41af60;
L_41af44:;
  x[9] = (uint32_t)(0x6ULL);
  goto L_41af60;
L_41af4c:;
  x[9] = (uint32_t)(0x7ULL);
  goto L_41af60;
L_41af54:;
  x[9] = (uint32_t)(0x8ULL);
  goto L_41af60;
L_41af5c:;
  x[9] = (uint32_t)(0x9ULL);
L_41af60:;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bd4UL)), 2); x[11] = (uint64_t)t; }
  x[10] = x[8] + (-160);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (216))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41af98;
  x[8] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_41af98;
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (216))), &t, 1); }
L_41af98:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41afa8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp23SetMagicStudyPartyAgainEP10ACTIONDATA
  goto L_41a8f0;
L_41afa4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_41a52c(0x41a52cUL, (void *)&asm_41a52c);
