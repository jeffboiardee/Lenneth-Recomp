#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field12KobokuC3WoodEP10ACTIONDATA @ 0x46f570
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

static lift_x01 asm_46f570(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[26] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_46f65c;
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[10] = x[8] + x[9] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10] + (244)), 4); x[12] = (uint64_t)t; }
  x[10] = x[10] + (244);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffffffeULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[10]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[13] = (uint64_t)t; }
  if (x[13] == 0) goto L_46f640;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 3));
  x[13] = x[13] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[15] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[13] = (uint64_t)t; }
  x[14] = x[14] & 0x7ULL;
  x[11] = (uint32_t)((uint32_t)x[11] << ((uint32_t)x[14] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[13]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_46f640;
  x[11] = (uint32_t)((uint32_t)x[12] | 0x10000000ULL);
  x[12] = (uint32_t)(0x118ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 4); }
  x[8] = x[8] + x[9] * x[12];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (248))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x903de0UL)), 8); v[0] = (u128)t; }
  x[13] = (uint32_t)(0x400ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffbULL);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (254))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (248))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (152))), &t, 8); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x903000UL);
  goto L_46f65c;
L_46f640:;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[8] + x[9] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (248))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (198))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (248))), &t, 4); }
L_46f65c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[27] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[24] = (uint64_t)t; }
  if (x[8] == 0) goto L_46f6e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[8] = (uint64_t)t; }
  x[9] = x[9] & 0x7ULL;
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[9] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_46f6e0;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[25] + x[27] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (152)), 4); v[0] = (u128)t; }
  x[8] = x[8] + (152);
  x[9] = (uint32_t)(0x3b800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  x[9] = (uint32_t)(0x8000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x44250000ULL);
  v[1] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_46fc28;
  x[9] = (uint32_t)(0x43000000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[8]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_46fc30;
  goto L_46fc38;
L_46f6e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_46fc28;
  x[10] = 0x46f708ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x903df8UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x903df8UL);
  switch (x[10]) { case 0x46f708ULL: goto L_46f708; case 0x46f7fcULL: goto L_46f7fc; case 0x46f880ULL: goto L_46f880; case 0x46f8ecULL: goto L_46f8ec; default: abort(); }  // jump table
L_46f708:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (244))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x200000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_46fc28;
  x[8] = (uint32_t)(0x118ULL);
  x[20] = x[25] + x[27] * x[8];
  x[21] = x[20];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (152)), 4); v[0] = (u128)t; }
  x[21] = x[21] + (152);
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)(0xc1800000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x41800000ULL);
  x[0] = sp + (32);
  x[1] = sp + (24);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (36))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20] + (156)), 4); v[0] = (u128)t; }
  x[20] = x[20] + (156);
  v[1] = (u128)(uint64_t)(0xc1000000ULL);
  x[2] = (uint32_t)(0x1ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (34))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x41000000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (38))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4437c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15CheckAttackRectEPK8PS1_RECTPS0_b
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_46fc28;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[0] = (uint32_t)(0x63ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfff0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  x[8] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(0x78ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_46fc30;
  goto L_46fc38;
L_46f7fc:;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[25] + x[27] * x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x903df0UL)), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (152))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x903000UL);
  if ((!fz && fn == fv)) goto L_46fc28;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  x[8] = (uint32_t)(0x78ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 4); }
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[25] + x[27] * x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x709ULL);
  v[1] = v[0];
  v[0] = (v[0] & ~ ((((u128)0x0ULL) << 64) | (u128)0x400000004ULL)) & (u128)0xffffffffffffffffULL;
  v[1] = (v[1] | ((((u128)0x0ULL) << 64) | (u128)0x1000000010000000ULL)) & (u128)0xffffffffffffffffULL;
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(v[0] >> (32 * 1)) << 32);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (197))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (244))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_46fc30;
  goto L_46fc38;
L_46f880:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 4); }
  if ((!fz && fn == fv)) goto L_46fc28;
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0xb4ULL);
  x[10] = (uint32_t)(0x118ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (40))), &t, 4); }
  x[8] = x[25] + x[27] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x37ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x3cULL);
  x[4] = (uint32_t)(0xfff0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_46fc30;
  goto L_46fc38;
L_46f8ec:;
  x[8] = (uint32_t)(0x118ULL);
  x[24] = x[25] + x[27] * x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24] + (152)), 8); v[0] = (u128)t; }
  x[24] = x[24] + (152);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x903de8UL)), 8); v[1] = (u128)t; }
  x[9] = x[24];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9] + (102)), 2); x[8] = (uint64_t)t; }
  x[9] = x[9] + (102);
  v[0] = lift_vf(2, v[0], v[1], 2);
  x[28] = x[24];
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[28]), &t, 8); }
  x[28] = x[28] + (4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 4); }
  if (!fz) goto L_46fbac;
  x[8] = (uint32_t)(0x2000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x118ULL);
  x[20] = x[25] + x[27] * x[8];
  x[21] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[1] = sp + (8);
  x[0] = x[20];
  x[2] = (uint32_t)((uint32_t)x[21]);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint32_t)x[21] + (2048));
  x[1] = sp + (8);
  x[0] = x[20];
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint32_t)x[21] + (4096));
  x[1] = sp + (8);
  x[0] = x[20];
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1800ULL);
  x[2] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[1] = sp + (8);
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint32_t)x[21] + (8192));
  x[1] = sp + (8);
  x[0] = x[20];
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x2800ULL);
  x[2] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[1] = sp + (8);
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint32_t)x[21] + (12288));
  x[1] = sp + (8);
  x[0] = x[20];
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3800ULL);
  x[2] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[1] = sp + (8);
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint32_t)x[21] + (16384));
  x[1] = sp + (8);
  x[0] = x[20];
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x4800ULL);
  x[2] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[1] = sp + (8);
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint32_t)x[21] + (20480));
  x[1] = sp + (8);
  x[0] = x[20];
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x5800ULL);
  x[2] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[1] = sp + (8);
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint32_t)x[21] + (24576));
  x[1] = sp + (8);
  x[0] = x[20];
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x6800ULL);
  x[2] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[1] = sp + (8);
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint32_t)x[21] + (28672));
  x[1] = sp + (8);
  x[0] = x[20];
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x7800ULL);
  x[2] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[1] = sp + (8);
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46e7d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBogSplashEP8CHARDATAP11rectint_tagii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[8] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[0] = (uint32_t)(0x46ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffc3000000ULL);
  v[9] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[0] = (uint32_t)(0x46ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfff8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[1] = (u128)t; }
  x[0] = (uint32_t)(0x47ULL);
  x[3] = (uint32_t)(0x7fULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[4] = (uint32_t)(0xfff0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[1] = (u128)t; }
  x[0] = (uint32_t)(0x47ULL);
  x[3] = (uint32_t)(0x7fULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[4] = (uint32_t)(0xffe8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[8] = (uint64_t)t; }
L_46fbac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_46fc28;
  x[8] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffc3800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[9] = (uint32_t)(0x5ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)(0x78ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[28]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[10] = x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1))), 1); x[11] = (uint64_t)t; }
  x[8] = x[8] & 0x7ULL;
  x[8] = (uint32_t)((uint32_t)x[12] << ((uint32_t)x[8] & 31));
  x[8] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (1))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[10] = x[25] + x[27] * x[10];
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffff7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (197))), &t, 1); }
L_46fc28:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_46fc38;
L_46fc30:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43e8a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11AttribCheckEP8CHARDATA
L_46fc38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_46fc6c;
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
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_46fc6c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_46f570(0x46f570UL, (void *)&asm_46f570);
