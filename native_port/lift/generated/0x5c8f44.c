#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN12CSoundDriver12ChangeVolumeEhj @ 0x4c8f44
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

static lift_x01 asm_4c8f44(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  if (x[0] == 0) goto L_4c9140;
  x[8] = (uint32_t)((uint32_t)x[1] & 0xffULL);
  x[9] = (uint32_t)(0x7fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[9]));
  x[13] = (uint32_t)(0x811ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (72))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x2040000ULL);
  x[9] = (uint32_t)((uint32_t)x[11] << 15);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[13]);
  x[8] = x[8] >> 32;
  x[10] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  if ((fz || fn != fv)) goto L_4c8fa4;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c8fbc;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c8fc4;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c9098;
  x[10] = (uint32_t)(0x4ULL);
  goto L_4c8fd0;
L_4c8fa4:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4c8fcc;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4c9098;
  x[10] = (uint32_t)(0x2ULL);
  goto L_4c8fd0;
L_4c8fbc:;
  x[10] = 0ULL;
  goto L_4c8fd0;
L_4c8fc4:;
  x[10] = (uint32_t)(0x3ULL);
  goto L_4c8fd0;
L_4c8fcc:;
  x[10] = (uint32_t)(0x1ULL);
L_4c8fd0:;
  x[13] = (uint32_t)(0x1cULL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0x910b98UL) + x[10] * x[13];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 4); x[13] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0x910b98UL);
  if (fz) goto L_4c8ff4;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50700UL)), &t, 4); }
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc50000UL);
L_4c8ff4:;
  x[14] = (uint32_t)(0x1cULL);
  x[14] = x[12] + x[10] * x[14];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 4); x[14] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[13]);
  if (fz) goto L_4c9014;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50704UL)), &t, 4); }
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc50000UL);
L_4c9014:;
  x[14] = (uint32_t)(0x1cULL);
  x[14] = x[12] + x[10] * x[14];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (12))), 4); x[14] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[13]);
  if (fz) goto L_4c9034;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50708UL)), &t, 4); }
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc50000UL);
L_4c9034:;
  x[14] = (uint32_t)(0x1cULL);
  x[14] = x[12] + x[10] * x[14];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (16))), 4); x[14] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[13]);
  if (fz) goto L_4c9054;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc5070cUL)), &t, 4); }
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc50000UL);
L_4c9054:;
  x[14] = (uint32_t)(0x1cULL);
  x[14] = x[12] + x[10] * x[14];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (20))), 4); x[14] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[13]);
  if (fz) goto L_4c9074;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50710UL)), &t, 4); }
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc50000UL);
L_4c9074:;
  x[14] = (uint32_t)(0x1cULL);
  x[10] = x[12] + x[10] * x[14];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 4); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[13]);
  if (fz) goto L_4c9094;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc50714UL)), &t, 4); }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc50000UL);
L_4c9094:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (72))), 2); x[12] = (uint64_t)t; }
L_4c9098:;
  x[12] = (uint32_t)((uint32_t)x[12] + (-2));
  x[11] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x4dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  if ((fc && !fz)) goto L_4c911c;
  x[13] = 0x4c90c8ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x910afcUL) + (x[12] << 0))), 1); x[14] = (uint64_t)t; }
  x[13] = x[13] + (x[14] << 2);
  x[9] = 0ULL;
  switch (x[13]) { case 0x4c90c8ULL: goto L_4c90c8; case 0x4c90d0ULL: goto L_4c90d0; case 0x4c90d8ULL: goto L_4c90d8; case 0x4c90e0ULL: goto L_4c90e0; case 0x4c90e8ULL: goto L_4c90e8; case 0x4c90f0ULL: goto L_4c90f0; case 0x4c90f8ULL: goto L_4c90f8; case 0x4c9100ULL: goto L_4c9100; case 0x4c9108ULL: goto L_4c9108; case 0x4c910cULL: goto L_4c910c; case 0x4c911cULL: goto L_4c911c; default: abort(); }  // jump table
L_4c90c8:;
  x[9] = (uint32_t)(0x1ULL);
  goto L_4c910c;
L_4c90d0:;
  x[9] = (uint32_t)(0x2ULL);
  goto L_4c910c;
L_4c90d8:;
  x[9] = (uint32_t)(0x3ULL);
  goto L_4c910c;
L_4c90e0:;
  x[9] = (uint32_t)(0x4ULL);
  goto L_4c910c;
L_4c90e8:;
  x[9] = (uint32_t)(0x5ULL);
  goto L_4c910c;
L_4c90f0:;
  x[9] = (uint32_t)(0x6ULL);
  goto L_4c910c;
L_4c90f8:;
  x[9] = (uint32_t)(0x9ULL);
  goto L_4c910c;
L_4c9100:;
  x[9] = (uint32_t)(0x8ULL);
  goto L_4c910c;
L_4c9108:;
  x[9] = (uint32_t)(0x7ULL);
L_4c910c:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0x910c24UL) + (x[9] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[11] = (uint64_t)t; }
L_4c911c:;
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[2]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 6);
  if (fz) goto L_4c912c;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (112))), &t, 4); }
L_4c912c:;
  x[9] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[10]);
  if ((uint32_t)x[9] == 0) goto L_4c9140;
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & ~(uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4c9140;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (80))), &t, 4); }
L_4c9140:;
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4c8f44(0x4c8f44UL, (void *)&asm_4c8f44);
