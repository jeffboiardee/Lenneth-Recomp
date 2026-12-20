#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x4905fc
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

static lift_x01 asm_4905fc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-64)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-64)) + 8), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  x[20] = x[2];
  x[21] = (uint32_t)((uint32_t)x[1]);
  x[19] = x[0];
  if ((((uint32_t)x[1] >> 0) & 1) == 0) goto L_490664;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
L_490664:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_490698;
  v[8] = (u128)(uint64_t)(0xbf000000ULL);
  if ((((uint32_t)x[21] >> 2) & 1) != 0) goto L_4906ac;
  v[9] = (u128)(uint64_t)(0x3f000000ULL);
  if ((((uint32_t)x[21] >> 4) & 1) != 0) goto L_4906e8;
L_49067c:;
  if ((((uint32_t)x[21] >> 1) & 1) != 0) goto L_490720;
L_490680:;
  if ((((uint32_t)x[21] >> 3) & 1) != 0) goto L_490758;
L_490684:;
  if ((((uint32_t)x[21] >> 5) & 1) != 0) goto L_490790;
L_490688:;
  if ((((uint32_t)x[21] >> 6) & 1) != 0) goto L_4907c4;
L_49068c:;
  if ((((uint32_t)x[21] >> 7) & 1) != 0) goto L_4907f8;
L_490690:;
  if ((((uint32_t)x[21] >> 8) & 1) != 0) goto L_49082c;
L_490694:;
  if ((((uint32_t)x[21] >> 9) & 1) != 0) goto L_490860;
L_490698:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[8] = (u128)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_4906ac:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 4), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[6] = (u128)(uint64_t)(0ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[8])));
  x[4] = (uint32_t)(0xffULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  v[9] = (u128)(uint64_t)(0x3f000000ULL);
  if ((((uint32_t)x[21] >> 4) & 1) == 0) goto L_49067c;
L_4906e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 4), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[6] = (u128)(uint64_t)(0ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[6])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  x[4] = (uint32_t)(0xffULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  if ((((uint32_t)x[21] >> 1) & 1) == 0) goto L_490680;
L_490720:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 4), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[6] = (u128)(uint64_t)(0ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[6])));
  x[4] = (uint32_t)(0xffULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  if ((((uint32_t)x[21] >> 3) & 1) == 0) goto L_490684;
L_490758:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 4), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[6] = (u128)(uint64_t)(0ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[6])));
  x[4] = (uint32_t)(0xffULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  if ((((uint32_t)x[21] >> 5) & 1) == 0) goto L_490688;
L_490790:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 4), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[8])));
  x[4] = (uint32_t)(0xffULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  if ((((uint32_t)x[21] >> 6) & 1) == 0) goto L_49068c;
L_4907c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 4), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  x[4] = (uint32_t)(0xffULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  if ((((uint32_t)x[21] >> 7) & 1) == 0) goto L_490690;
L_4907f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 4), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[8])));
  x[4] = (uint32_t)(0xffULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  if ((((uint32_t)x[21] >> 8) & 1) == 0) goto L_490694;
L_49082c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 4), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  x[4] = (uint32_t)(0xffULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  if ((((uint32_t)x[21] >> 9) & 1) == 0) goto L_490698;
L_490860:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 4), 4); v[6] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (32))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[21] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0ULL);
  v[7] = (u128)(uint64_t)(0x3f800000ULL);
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[6]) + lift_f32(v[7])));
  x[4] = (uint32_t)(0xffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[8] = (u128)t; }
  sp = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4905fc(0x4905fcUL, (void *)&asm_4905fc);
