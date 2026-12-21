#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17SystemCharOutMainP14windowdata_tag @ 0x404e1c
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

static lift_x01 asm_404e1c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (-64)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (-64)) + 8), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[23] = (uint64_t)t; }
  x[8] = x[8] + (x[3] << 2);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[12] = (uint64_t)t; }
  x[19] = x[0];
  x[21] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[20] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((uint32_t)x[12] & 0x3fULL);
  if ((!fz && fn == fv)) goto L_404e9c;
L_404e78:;
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4061f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17MARUButtonProcessP14windowdata_tagiiii
  return lift_x01{x[0], x[1]};
L_404e9c:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_405238;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_404edc;
L_404eac:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_404f18;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_404f18;
  x[2] = (uint32_t)((uint32_t)x[20] + (2));
  x[0] = (uint32_t)(0x7ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x405914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13SystemCharOutiiii
  x[1] = (uint32_t)((uint32_t)x[21] + (-2));
  x[2] = (uint32_t)((uint32_t)x[20] + (-4));
  x[0] = x[19];
  goto L_405264;
L_404edc:;
  x[8] = (uint32_t)((uint32_t)x[1] & 0xfffffffcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x28ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_404f20;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_404f60;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_404f60;
  x[0] = (uint32_t)((uint32_t)x[1] + (4));
L_404efc:;
  x[2] = (uint32_t)((uint32_t)x[20] + (2));
  x[1] = (uint32_t)((uint32_t)x[21]);
L_404f04:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x405914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13SystemCharOutiiii
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  goto L_405264;
L_404f18:;
  x[0] = (uint32_t)(0x6ULL);
  goto L_405280;
L_404f20:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_404f68;
  x[8] = (uint32_t)((uint32_t)x[1] + (-6));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_40529c;
  x[10] = 0x404f4cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x902382UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902382UL);
  switch (x[10]) { case 0x404f4cULL: goto L_404f4c; case 0x405140ULL: goto L_405140; case 0x405154ULL: goto L_405154; case 0x405168ULL: goto L_405168; case 0x40517cULL: goto L_40517c; case 0x405190ULL: goto L_405190; case 0x4051a4ULL: goto L_4051a4; default: abort(); }  // jump table
L_404f4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1288);
  goto L_4051b4;
L_404f60:;
  x[0] = (uint32_t)((uint32_t)x[1]);
  goto L_405280;
L_404f68:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4050c8;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x17ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4050dc;
  x[0] = (uint32_t)(0x17ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x405914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13SystemCharOutiiii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21] + (252));
  x[0] = (uint32_t)(0x18ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x405914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13SystemCharOutiiii
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[9] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2c800000ULL);
  x[10] = (uint32_t)((uint32_t)x[21] + (16));
  x[11] = (uint32_t)((uint32_t)x[21] + (256));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (22))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[20] + (16));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (36))), &t, 2); }
  x[13] = (uint32_t)(0xc03cULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (38))), &t, 2); }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x7fc40000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)(0xc040ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (16))), &t, 4); }
  x[9] = (uint32_t)(0xd03cULL);
  x[10] = (uint32_t)(0xd040ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[14] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (32))), 16); v[2] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x10ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x38ULL);
  x[10] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[15] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3fc0ULL) | ((x[8] << 6) & 0x3fc0ULL);
  x[8] = x[15] + x[11] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[12]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0x38ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[12] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3fc0ULL) | ((x[8] << 6) & 0x3fc0ULL);
  x[8] = x[15] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[9] = (uint64_t)t; }
  x[10] = x[12] + (48);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[13]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 8); }
L_4050b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_4050c8:;
  x[0] = (uint32_t)(0x19ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x405914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13SystemCharOutiiii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[1] = (uint64_t)t; }
L_4050dc:;
  x[8] = (uint32_t)((uint32_t)x[1] + (-26));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_40510c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_40512c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4052ac;
  x[0] = (uint32_t)((uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  goto L_404f04;
L_40510c:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x16ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4052b4;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x2000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << ((uint32_t)x[1] & 31));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x600000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4052b4;
L_40512c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[3] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[1]);
L_405134:;
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  goto L_405288;
L_405140:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1290);
  goto L_4051b4;
L_405154:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1292);
  goto L_4051b4;
L_405168:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1294);
  goto L_4051b4;
L_40517c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1296);
  goto L_4051b4;
L_405190:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1298);
  goto L_4051b4;
L_4051a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1300);
L_4051b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xf0ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4051e0;
  x[9] = (uint32_t)(((uint32_t)x[8] >> 6) & 0x1ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x80ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x10ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  goto L_404e78;
L_4051e0:;
  if ((((uint32_t)x[8] >> 11) & 1) != 0) goto L_404eac;
  if ((((uint32_t)x[8] >> 8) & 1) != 0) goto L_405238;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_40529c;
  x[9] = (uint32_t)((uint32_t)x[8] << 29);
  x[10] = (uint32_t)(0x28ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)(0x2aULL);
  x[9] = (uint32_t)((uint32_t)x[10] & (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 31));
  x[12] = (uint32_t)(0x29ULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)(0x2bULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x2ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[0] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_405280;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_405280;
  x[0] = (uint32_t)((uint32_t)x[0] | 0x4ULL);
  goto L_404efc;
L_405238:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_40527c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_40527c;
  x[2] = (uint32_t)((uint32_t)x[20] + (2));
  x[0] = (uint32_t)(0x9ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x405914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13SystemCharOutiiii
  x[2] = (uint32_t)((uint32_t)x[20] + (-3));
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
L_405264:;
  x[3] = (uint32_t)((uint32_t)x[22]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x405e4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16ButtonPushEffectP14windowdata_tagiii
  return lift_x01{x[0], x[1]};
L_40527c:;
  x[0] = (uint32_t)(0x8ULL);
L_405280:;
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
L_405288:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x405914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13SystemCharOutiiii
  return lift_x01{x[0], x[1]};
L_40529c:;
  x[2] = (uint32_t)((uint32_t)x[20] + (2));
  x[0] = (uint32_t)(0xbULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  goto L_405288;
L_4052ac:;
  x[0] = (uint32_t)(0x19ULL);
  goto L_405134;
L_4052b4:;
  x[8] = (uint32_t)((uint32_t)x[1] + (-30));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_40512c;
  x[22] = (uint32_t)((uint32_t)x[1] + (-15));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_40540c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[24] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x8080ULL);
  x[10] = (uint32_t)((uint32_t)x[21]);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x64800000ULL);
  x[11] = (uint32_t)(0x14ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[20] << 16) & 0xffff0000ULL));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[22] << 2));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 3) & 0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 10);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[11] << 2));
  x[9] = (uint32_t)((uint32_t)x[22] | 0x7f80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  x[11] = (uint32_t)(0x38ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[14] = (uint64_t)t; }
  x[13] = (uint32_t)(0xa00ULL);
  x[11] = (x[11] & ~0x3fc0ULL) | ((x[24] << 6) & 0x3fc0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[15] = (uint64_t)t; }
  x[8] = x[14] + x[8] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  x[8] = x[14] + x[8] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[12] = (uint64_t)t; }
  x[13] = x[9];
  x[14] = (uint32_t)(0x200ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[13] = (x[13] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 8); x[12] = (uint64_t)t; }
  x[9] = x[9] + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4d60UL)), 8); x[13] = (uint64_t)t; }
  x[12] = x[12] & 0xfffffffffffffffcULL;
  x[12] = x[12] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d20UL)), 8); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] >> 4);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x10ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xfULL) | (((uint32_t)x[13] >> 6) & 0xfULL));
  x[12] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[12] = (uint64_t)t; }
  x[13] = x[9] + (16);
  x[12] = x[12] & 0xfffffffffffffffcULL;
  x[12] = x[12] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[10]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[1] = (uint64_t)t; }
L_40540c:;
  x[8] = (uint32_t)((uint32_t)x[1] + (-48));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4050b4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[3] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x405ae0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13SystemItemOutiiii
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void SystemCharOutMain(windowdata_tag *param_1)
{
  asm_404e1c((uint64_t)(uintptr_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_404e1c(0x404e1cUL, (void *)&asm_404e1c);
