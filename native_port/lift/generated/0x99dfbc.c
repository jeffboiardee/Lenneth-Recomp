#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// jinit_color_deconverter @ 0x89dfbc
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

static lift_x01 asm_89dfbc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = 0x38ULL;
  x[29] = sp;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[20] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (648))), &t, 8); }
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint64_t t = (uint64_t)(0x89dfa0ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = 0x89dfa0ULL;
  if ((!fc || fz)) goto L_89e090;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89e0cc;
L_89e010:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (396))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_89e040;
  x[1] = (uint32_t)((uint32_t)x[0] & 0xfffffffbULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89e040;
L_89e024:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  x[3] = (uint32_t)(0x1cULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[0] = (uint64_t)t; }
L_89e040:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[2] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_89e0a8;
L_89e050:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89e20c;
L_89e058:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x1cULL);
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_89e070:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[1] != 0) goto L_89e080;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 4); x[0] = (uint64_t)t; }
L_89e080:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (148))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
L_89e090:;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x96ae10UL) + ((uint64_t)(uint32_t)(uint32_t)x[2] << 0))), 1); x[1] = (uint64_t)t; }
  x[2] = 0x89e0a8ULL;
  x[1] = x[2] + ((uint64_t)(int64_t)(int8_t)(uint32_t)x[1] << 2);
  switch (x[1]) { case 0x89e0a8ULL: goto L_89e0a8; case 0x89e0c0ULL: goto L_89e0c0; case 0x89e0ecULL: goto L_89e0ec; case 0x89e128ULL: goto L_89e128; case 0x89e13cULL: goto L_89e13c; case 0x89e168ULL: goto L_89e168; case 0x89e194ULL: goto L_89e194; case 0x89e1c4ULL: goto L_89e1c4; case 0x89e390ULL: goto L_89e390; case 0x89e3c0ULL: goto L_89e3c0; case 0x89e3d0ULL: goto L_89e3d0; case 0x89e438ULL: goto L_89e438; default: abort(); }  // jump table
L_89e0a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x96ae18UL) + ((uint64_t)(uint32_t)(uint32_t)x[1] << 0))), 1); x[1] = (uint64_t)t; }
  x[3] = 0x89e0c0ULL;
  x[1] = x[3] + ((uint64_t)(int64_t)(int8_t)(uint32_t)x[1] << 2);
  switch (x[1]) { case 0x89e0c0ULL: goto L_89e0c0; case 0x89e154ULL: goto L_89e154; case 0x89e180ULL: goto L_89e180; case 0x89e1acULL: goto L_89e1ac; case 0x89e1dcULL: goto L_89e1dc; case 0x89e3a8ULL: goto L_89e3a8; case 0x89e3d8ULL: goto L_89e3d8; case 0x89e3e8ULL: goto L_89e3e8; case 0x89e450ULL: goto L_89e450; default: abort(); }  // jump table
L_89e0c0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89e010;
L_89e0cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  x[3] = (uint32_t)(0xbULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[0] = (uint64_t)t; }
  goto L_89e010;
L_89e0ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89e0cc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (396))), 4); x[2] = (uint64_t)t; }
  if ((uint32_t)x[2] != 0) goto L_89e024;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[2] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_89e050;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x96ae20UL) + ((uint64_t)(uint32_t)(uint32_t)x[3] << 1))), 2); x[3] = (uint64_t)t; }
  x[4] = 0x89e128ULL;
  x[3] = x[4] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[3] << 2);
  switch (x[3]) { case 0x89e410ULL: goto L_89e410; case 0x89e428ULL: goto L_89e428; case 0x89e434ULL: goto L_89e434; case 0x89e440ULL: goto L_89e440; case 0x8de050ULL: goto L_8de050; default: abort(); }  // jump table
L_89e128:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89e010;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
L_89e13c:;
  x[3] = (uint32_t)(0xbULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[0] = (uint64_t)t; }
  goto L_89e010;
L_89e154:;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[1] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (144))), &t, 4); }
  if ((fc && !fz)) goto L_89e058;
L_89e168:;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x96ae2cUL) + ((uint64_t)(uint32_t)(uint32_t)x[0] << 0))), 1); x[0] = (uint64_t)t; }
  x[1] = 0x89e180ULL;
  x[0] = x[1] + ((uint64_t)(int64_t)(int8_t)(uint32_t)x[0] << 2);
  switch (x[0]) { case 0x89e224ULL: goto L_89e224; case 0x89e2a8ULL: goto L_89e2a8; case 0x89e458ULL: goto L_89e458; default: abort(); }  // jump table
L_89e180:;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[1] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (144))), &t, 4); }
  if ((fc && !fz)) goto L_89e058;
L_89e194:;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x96ae34UL) + ((uint64_t)(uint32_t)(uint32_t)x[0] << 1))), 2); x[0] = (uint64_t)t; }
  x[1] = 0x89e1acULL;
  x[0] = x[1] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[0] << 2);
  switch (x[0]) { case 0x89e1ecULL: goto L_89e1ec; case 0x89e2f0ULL: goto L_89e2f0; case 0x89e3e8ULL: goto L_89e3e8; case 0x89e418ULL: goto L_89e418; case 0x8de058ULL: goto L_8de058; default: abort(); }  // jump table
L_89e1ac:;
  x[1] = (uint32_t)(0x4ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (144))), &t, 4); }
  if (fz) goto L_89e214;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89e058;
L_89e1c4:;
  x[0] = x[19];
  { uint64_t t = (uint64_t)(0x89dec0ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[1] = 0x89dec0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89d09cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89d09c
  goto L_89e070;
L_89e1dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (144))), &t, 4); }
  if (!fz) goto L_89e058;
L_89e1ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (396))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89e44c;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89e058;
  { uint64_t t = (uint64_t)(0x89d2e0ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[0] = 0x89d2e0ULL;
  goto L_89e070;
L_89e20c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (144))), &t, 4); }
L_89e214:;
  { uint64_t t = (uint64_t)(0x89dba8ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[0] = 0x89dba8ULL;
  goto L_89e070;
L_89e224:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (396))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89e400;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89e45c;
  { uint64_t t = (uint64_t)(0x89d784ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[0] = 0x89d784ULL;
L_89e240:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (648))), 8); x[20] = (uint64_t)t; }
  x[2] = 0x1800ULL;
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (48))), &t, 8); }
  x[4] = 0x8000ULL;
  x[3] = 0x0ULL;
  x[2] = 0x0ULL;
  x[1] = 0x0ULL;
L_89e270:;
  x[5] = x[0] + (x[1] << 3);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[0] + (x[1] << 3))), &t, 8); }
  x[1] = x[1] + (1);
  x[2] = x[2] + (16384);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(0x100ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = x[3] + (36864);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[5] + (2048))), &t, 8); }
  x[6] = x[4] + (4096);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[5] + (4096))), &t, 8); }
  x[2] = x[2] + (3211);
  x[3] = x[7] + (1606);
  x[4] = x[6] + (3375);
  if (!fz) goto L_89e270;
  goto L_89e070;
L_89e2a8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[1] = (uint64_t)t; }
L_89e2ac:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0x89dfa4ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[0] = 0x89dfa4ULL;
  if ((fz || fn != fv)) goto L_89e070;
  x[2] = 0xf4ULL;
  x[1] = (uint32_t)((uint32_t)x[1] + (-2));
  x[3] = (uint32_t)(0x60ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 8); x[0] = (uint64_t)t; }
  x[1] = x[2] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[1] * (uint64_t)(uint32_t)(uint32_t)x[3]);
  x[2] = x[0] + (148);
  x[0] = x[0] + x[1];
L_89e2e0:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[2]), &t, 4); }
  x[2] = x[2] + (96);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89e2e0;
  goto L_89e070;
L_89e2f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(0x89d19cULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[2] = 0x400ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (648))), 8); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
  x[2] = 0x400ULL;
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (24))), &t, 8); }
  x[2] = 0x800ULL;
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (32))), &t, 8); }
  x[2] = 0x800ULL;
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (40))), &t, 8); }
  x[5] = 0x9980ULL;
  x[4] = 0xd180ULL;
  x[3] = 0xfffffffffe3affffULL;
  x[2] = 0xfffffffffe99ffffULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[9] = (uint64_t)t; }
  x[5] = (x[5] & ~0xffff0000ULL) | 0x580000ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); x[8] = (uint64_t)t; }
  x[4] = (x[4] & ~0xffff0000ULL) | 0xb60000ULL;
L_89e390:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[7] = (uint64_t)t; }
  x[3] = (x[3] & ~0xffffULL) | 0xde00ULL;
  x[2] = (x[2] & ~0xffffULL) | 0x9680ULL;
  x[1] = 0x0ULL;
L_89e3a0:;
  x[6] = (uint64_t)((int64_t)x[2] >> 16);
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[9] + (x[1] << 2))), &t, 4); }
L_89e3a8:;
  x[6] = (uint64_t)((int64_t)x[3] >> 16);
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (x[1] << 2))), &t, 4); }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[7] + (x[1] << 3))), &t, 8); }
  x[2] = x[2] + (180224);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[0] + (x[1] << 3))), &t, 8); }
  x[1] = x[1] + (1);
L_89e3c0:;
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(0x100ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = x[3] + (229376);
  x[4] = x[4] + (-90112);
  x[5] = x[5] + (-45056);
L_89e3d0:;
  x[2] = x[2] + (3539);
  x[3] = x[3] + (2884);
L_89e3d8:;
  x[4] = x[4] + (-3491);
  x[5] = x[5] + (-51);
  if (!fz) goto L_89e3a0;
  goto L_89e070;
L_89e3e8:;
  x[0] = x[19];
  { uint64_t t = (uint64_t)(0x89d19cULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[1] = 0x89d19cULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89d09cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89d09c
  goto L_89e070;
L_89e400:;
  { uint64_t t = (uint64_t)(0x89d25cULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[0] = 0x89d25cULL;
  goto L_89e240;
L_89e410:;
  x[0] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (144))), &t, 4); }
L_89e418:;
  { uint64_t t = (uint64_t)(0x89dc20ULL); memcpy((void *)((x[20] + (8))), &t, 8); }
  x[0] = 0x89dc20ULL;
  goto L_89e070;
L_89e428:;
  x[0] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (144))), &t, 4); }
  goto L_89e058;
L_89e434:;
  x[0] = (uint32_t)(0x4ULL);
L_89e438:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (144))), &t, 4); }
  goto L_89e058;
L_89e440:;
  x[0] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (144))), &t, 4); }
  goto L_89e2ac;
L_89e44c:;
  x[0] = 0x89d000ULL;
L_89e450:;
  x[0] = x[0] + (2076);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (8))), &t, 8); }
L_89e458:;
  goto L_89e070;
L_89e45c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x1cULL);
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_89e240;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_jinit_color_deconverter(long *param_1) LIFT_C_LABEL("jinit_color_deconverter");
void lift_c_jinit_color_deconverter(long *param_1)
{
  asm_89dfbc((uint64_t)(uintptr_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_89dfbc(0x89dfbcUL, (void *)&asm_89dfbc);
