#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x860480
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

static lift_x01 asm_860480(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[1]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (360))), 4); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (752))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (768))), 8); x[13] = (uint64_t)t; }
  x[6] = (x[6] >> 13) & 0x1ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (776))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (760))), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (784))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (792))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (744))), 4); x[5] = (uint64_t)t; }
  if ((fc && !fz)) goto L_8604d8;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x966a7cUL) + ((uint64_t)(uint32_t)(uint32_t)x[1] << 1))), 2); x[1] = (uint64_t)t; }
  x[11] = 0x8604c8ULL;
  x[1] = x[11] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[1] << 2);
  switch (x[1]) { case 0x8604c8ULL: goto L_8604c8; case 0x8604d8ULL: goto L_8604d8; case 0x8604dcULL: goto L_8604dc; case 0x86067cULL: goto L_86067c; case 0x860754ULL: goto L_860754; default: abort(); }  // jump table
L_8604c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[2]), 1); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_860850;
L_8604d8:;
  return lift_x01{x[0], x[1]};
L_8604dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[2]), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_860868;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)((uint32_t)x[1]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_860bc4;
  if (x[9] == 0) goto L_860bc4;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[11] = (uint32_t)(0xffffULL);
  x[0] = x[0] + (1);
  x[0] = x[3] + (x[0] << 3);
  goto L_860558;
L_86051c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (707))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (709))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (2))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (711))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (4))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (5))), &t, 1); }
L_86054c:;
  x[3] = x[3] + (8);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_860558:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (6))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (7))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] << 8);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_860acc;
  if ((uint32_t)x[1] == 0) goto L_86051c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[2] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[1]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (716))), 2); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (32768));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1))), 2); x[2] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[2] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[2] >> 16));
  x[2] = (uint32_t)((uint32_t)x[2] >> 16);
  x[8] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[2]);
  if ((uint32_t)x[6] != 0) goto L_8605c4;
  x[2] = (uint32_t)((uint32_t)x[2] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint64_t)t; }
L_8605c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[13] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[3]), &t, 1); }
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (718))), 2); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[13] << 3))), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[2]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 1))), 2); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + (32768));
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[8] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[2] >> 16));
  x[2] = (uint32_t)((uint32_t)x[2] >> 16);
  x[8] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[2]);
  if ((uint32_t)x[6] != 0) goto L_860618;
  x[2] = (uint32_t)((uint32_t)x[2] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint64_t)t; }
L_860618:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (5))), 1); x[2] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[3] + (3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[3] + (2))), &t, 1); }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 1); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (720))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1))), 2); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (32768));
  x[1] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[2] * (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] >> 16));
  x[1] = (uint32_t)((uint32_t)x[1] >> 16);
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  if ((uint32_t)x[6] != 0) goto L_86066c;
  x[1] = (uint32_t)((uint32_t)x[1] & 0xffULL);
  x[2] = (uint32_t)((uint32_t)x[2] >> 8);
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3))), 8); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(uint32_t)(uint32_t)x[2] << 1))), 2); x[2] = (uint64_t)t; }
L_86066c:;
  x[1] = (uint32_t)((uint32_t)x[2] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + (5))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (4))), &t, 1); }
  goto L_86054c;
L_86067c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[2]), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86097c;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)((uint32_t)x[1]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_860b30;
  if (x[9] == 0) goto L_860b30;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[11] = (uint32_t)(0xffffULL);
  x[0] = x[0] + (1);
  x[0] = x[3] + (x[0] << 2);
  goto L_8606d8;
L_8606bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (713))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (1))), &t, 1); }
L_8606cc:;
  x[3] = x[3] + (4);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_8606d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] << 8);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_860aa8;
  if ((uint32_t)x[1] == 0) goto L_8606bc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[1]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (722))), 2); x[13] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[13]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (32768));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[2] * (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] >> 16));
  x[1] = (uint32_t)((uint32_t)x[1] >> 16);
  x[8] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  if ((uint32_t)x[6] != 0) goto L_860744;
  x[1] = (uint32_t)((uint32_t)x[1] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3))), 8); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint64_t)t; }
L_860744:;
  x[1] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  goto L_8606cc;
L_860754:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[2]), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_860a0c;
  if (x[7] == 0) goto L_861184;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[0] = x[0] + (1);
  x[10] = x[0] << 3;
  x[10] = x[10] - (x[0] << 1);
  x[10] = x[3] + x[10];
  goto L_8607d4;
L_860780:;
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(uint32_t)(uint32_t)x[6] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (1))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (3))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (5))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (4))), &t, 1); }
L_8607c8:;
  x[3] = x[3] + (6);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_8607d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (826))), 2); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[6] << 8));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (5))), 1); x[2] = (uint64_t)t; }
  if (!fz) goto L_860780;
  x[11] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[8] << 8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (828))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_860780;
  x[11] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[9] << 8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (830))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_860780;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (707))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (709))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (711))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (4))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (5))), &t, 1); }
  goto L_8607c8;
L_860850:;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x966a8cUL) + ((uint64_t)(uint32_t)(uint32_t)x[1] << 1))), 2); x[1] = (uint64_t)t; }
  x[2] = 0x860868ULL;
  x[1] = x[2] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[1] << 2);
  switch (x[1]) { case 0x860d3cULL: goto L_860d3c; case 0x860ed0ULL: goto L_860ed0; default: abort(); }  // jump table
L_860868:;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)((uint32_t)x[1]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_861034;
  if (x[8] == 0) goto L_861034;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[9] = (uint32_t)((uint32_t)x[0] + (-1));
  x[10] = (uint32_t)(0xffULL);
  x[9] = x[9] + (1);
  x[9] = x[3] + (x[9] << 2);
  goto L_8608c0;
L_86089c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
L_8608b4:;
  x[3] = x[3] + (4);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_8608c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86113c;
  if ((uint32_t)x[0] == 0) goto L_86089c;
  x[7] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[0]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (716))), 2); x[1] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[7]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[2] = (uint64_t)t; }
  x[5] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[5]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[2] << 0))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[1] + (128));
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[7] * (uint32_t)x[2]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] >> 8));
  x[1] = (x[1] >> 8) & 0xffULL;
  if ((uint32_t)x[6] != 0) goto L_86090c;
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[1] << 0))), 1); x[1] = (uint64_t)t; }
L_86090c:;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (718))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[0] << 0))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[1] + (128));
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[7] * (uint32_t)x[2]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] >> 8));
  x[1] = (x[1] >> 8) & 0xffULL;
  if ((uint32_t)x[6] != 0) goto L_860940;
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[1] << 0))), 1); x[1] = (uint64_t)t; }
L_860940:;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (720))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[1]);
  x[5] = (uint32_t)((uint32_t)x[5] + (128));
  x[0] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[7] * (uint32_t)x[0]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] >> 8));
  x[0] = (x[0] >> 8) & 0xffULL;
  if ((uint32_t)x[6] != 0) goto L_860974;
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
L_860974:;
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
  goto L_8608b4;
L_86097c:;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)((uint32_t)x[1]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_860fc8;
  if (x[8] == 0) goto L_860fc8;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  x[7] = (uint32_t)(0xffULL);
  x[2] = x[2] + (1);
  x[2] = x[3] + (x[2] << 1);
  if ((uint32_t)x[6] != 0) goto L_860cfc;
  goto L_8609f0;
L_8609b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (722))), 2); x[6] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[7] - (uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[5] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[6]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[5] << 0))), 1); x[5] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (128));
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0] * (uint32_t)x[5]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] >> 8));
  x[0] = (x[0] >> 8) & 0xffULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
L_8609e4:;
  x[3] = x[3] + (2);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_8609f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_861164;
  if ((uint32_t)x[0] != 0) goto L_8609b4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  goto L_8609e4;
L_860a0c:;
  if (x[8] == 0) goto L_860f58;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[5] = x[0] + (1);
  x[5] = x[5] + (x[5] << 1);
  x[5] = x[3] + x[5];
  goto L_860a5c;
L_860a28:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[2] = (uint64_t)t; }
L_860a2c:;
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[1]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[2]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[1] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[2] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
L_860a50:;
  x[3] = x[3] + (3);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_860a5c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (826))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[1] = (uint64_t)t; }
  if (!fz) goto L_860a28;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (828))), 2); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[2] = (uint64_t)t; }
  if (!fz) goto L_860a2c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (830))), 2); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_860a2c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
  goto L_860a50;
L_860aa8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3))), 8); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(uint32_t)(uint32_t)x[2] << 1))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (1))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[1] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  goto L_8606cc;
L_860acc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[14] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (5))), 1); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 1); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 1))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (1))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[1] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), 8); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (3))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[1] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (2))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (5))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[1] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (4))), &t, 1); }
  goto L_86054c;
L_860b30:;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[7] = (uint32_t)(0xffffULL);
  x[0] = x[0] + (1);
  x[0] = x[3] + (x[0] << 2);
  goto L_860b64;
L_860b48:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (713))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (1))), &t, 1); }
L_860b58:;
  x[3] = x[3] + (4);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_860b64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] << 8);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  if ((uint32_t)x[1] == 0) goto L_860b48;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_860b58;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[5] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[7] - (uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[6] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[5] << 8);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[8] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[6]);
  x[5] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[1] + (32768));
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2] * (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] >> 16));
  x[1] = (uint32_t)((uint32_t)x[1] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (1))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[1] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  goto L_860b58;
L_860bc4:;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[7] = (uint32_t)(0xffffULL);
  x[0] = x[0] + (1);
  x[0] = x[3] + (x[0] << 3);
  goto L_860c18;
L_860bdc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (707))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (709))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (2))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (711))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (4))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (5))), &t, 1); }
L_860c0c:;
  x[3] = x[3] + (8);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_860c18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (6))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (7))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] << 8);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  if ((uint32_t)x[1] == 0) goto L_860bdc;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_860c0c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[9] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[7] - (uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (5))), 1); x[6] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (32768));
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[5] * (uint32_t)x[2]);
  x[8] = (uint32_t)((uint32_t)x[8] + (32768));
  x[6] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[6]);
  x[2] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[2] >> 16));
  x[6] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[6]);
  x[2] = (uint32_t)((uint32_t)x[2] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + (1))), &t, 1); }
  x[2] = (uint32_t)((uint32_t)x[2] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[3]), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[1]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (32768));
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[5] * (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[2] >> 16));
  x[2] = (uint32_t)((uint32_t)x[2] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + (3))), &t, 1); }
  x[2] = (uint32_t)((uint32_t)x[2] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + (2))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[5] * (uint32_t)x[2]);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] >> 16));
  x[1] = (uint32_t)((uint32_t)x[1] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (5))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[1] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (4))), &t, 1); }
  goto L_860c0c;
L_860ce8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
L_860cf0:;
  x[3] = x[3] + (2);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_860cfc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_861174;
  if ((uint32_t)x[0] == 0) goto L_860ce8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (722))), 2); x[6] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[7] - (uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[5] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[6]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[5] << 0))), 1); x[5] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (128));
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0] * (uint32_t)x[5]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] >> 8));
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 8));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  goto L_860cf0;
L_860d3c:;
  x[1] = (uint32_t)(0x7ULL);
  x[5] = (uint32_t)(0x0ULL);
  x[9] = (uint32_t)((uint32_t)x[1]);
  x[8] = (uint32_t)(0x7f7fULL);
  if ((uint32_t)x[0] == 0) goto L_8604d8;
L_860d50:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (832))), 2); x[7] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[6] >> ((uint32_t)x[1] & 31)));
  x[2] = (uint32_t)((uint32_t)x[2] & 0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_860d84;
  if ((uint32_t)x[1] != 0) goto L_860da4;
L_860d6c:;
  x[3] = x[3] + (1);
  x[1] = (uint32_t)(0x7ULL);
L_860d74:;
  x[5] = (uint32_t)((uint32_t)x[5] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_860d50;
  return lift_x01{x[0], x[1]};
L_860d84:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[2] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[1]);
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[7] & 31)));
  x[6] = (uint32_t)((uint32_t)x[7] & (uint32_t)x[6]);
  x[2] = (uint32_t)((uint32_t)x[2] << ((uint32_t)x[1] & 31));
  x[6] = (uint32_t)((uint32_t)x[6] | (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)(x[3]), &t, 1); }
  if ((uint32_t)x[1] == 0) goto L_860d6c;
L_860da4:;
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  goto L_860d74;
L_860ed0:;
  if (x[8] == 0) goto L_86122c;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[5] = (uint32_t)(0x6ULL);
  x[7] = (uint32_t)(0x0ULL);
  x[11] = (uint32_t)((uint32_t)x[5]);
  x[10] = (uint32_t)(0x3f3fULL);
  goto L_860f00;
L_860eec:;
  x[3] = x[3] + (1);
  x[5] = (uint32_t)(0x6ULL);
L_860ef4:;
  x[7] = (uint32_t)((uint32_t)x[7] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_860f00:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (832))), 2); x[6] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8610fc;
  x[6] = (uint32_t)((uint32_t)x[1] << 4);
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[6] | (uint64_t)(uint32_t)((uint32_t)x[1] << 2));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> ((uint32_t)x[9] & 31)));
  x[6] = (uint32_t)((uint32_t)x[6] | (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[2]);
  x[1] = (uint32_t)((uint32_t)x[6] | (uint64_t)(uint32_t)((uint32_t)x[1] << 6));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[1] << 0))), 1); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] >> 6);
  x[1] = (uint32_t)((uint32_t)x[1] << ((uint32_t)x[5] & 31));
  x[2] = (uint32_t)((uint32_t)x[1] | (uint32_t)x[2]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[2]);
L_860f48:;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[3]), &t, 1); }
  if ((uint32_t)x[5] == 0) goto L_860eec;
  x[5] = (uint32_t)((uint32_t)x[5] + (-2));
  goto L_860ef4;
L_860f58:;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[2] = x[0] + (1);
  x[2] = x[2] + (x[2] << 1);
  x[2] = x[3] + x[2];
  goto L_860f7c;
L_860f70:;
  x[3] = x[3] + (3);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_860f7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (826))), 2); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_860f70;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (828))), 2); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_860f70;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (830))), 2); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_860f70;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
  goto L_860f70;
L_860fc8:;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  x[7] = (uint32_t)(0xffULL);
  x[2] = x[2] + (1);
  x[2] = x[3] + (x[2] << 1);
  goto L_860ff4;
L_860fe0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
L_860fe8:;
  x[3] = x[3] + (2);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_860ff4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_860fe0;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_860fe8;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[6] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[0]);
  x[1] = (uint32_t)((uint32_t)x[7] - (uint32_t)x[0]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[5] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[6]);
  x[0] = (uint32_t)((uint32_t)x[0] + (128));
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[1] * (uint32_t)x[5]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] >> 8));
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 8));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  goto L_860fe8;
L_861034:;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[7] = (uint32_t)((uint32_t)x[0] + (-1));
  x[8] = (uint32_t)(0xffULL);
  x[7] = x[7] + (1);
  x[7] = x[3] + (x[7] << 2);
  goto L_861070;
L_86104c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
L_861064:;
  x[3] = x[3] + (4);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_861070:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_86104c;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_861064;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[6] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[0]);
  x[1] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[5] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[6]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[9] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[6] + (128));
  x[5] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[1] * (uint32_t)x[2]);
  x[5] = (uint32_t)((uint32_t)x[5] + (128));
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[9]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[2]);
  x[0] = (uint32_t)((uint32_t)x[0] + (128));
  x[2] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[2] >> 8));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 8));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[2] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[1] * (uint32_t)x[2]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[2] >> 8));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 8));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[1] * (uint32_t)x[2]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] >> 8));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 8));
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (2))), &t, 1); }
  goto L_861064;
L_8610fc:;
  x[6] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[5]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[1] = (uint64_t)t; }
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> ((uint32_t)x[6] & 31)));
  x[2] = (uint32_t)((uint32_t)x[6] & (uint32_t)x[2]);
  x[1] = (uint32_t)((uint32_t)x[1] << ((uint32_t)x[5] & 31));
  x[2] = (uint32_t)((uint32_t)x[2] | (uint32_t)x[1]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[2]);
  goto L_860f48;
L_86113c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[2] << 0))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[3]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[1] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
  goto L_8608b4;
L_861164:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  goto L_8609e4;
L_861174:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  goto L_860cf0;
L_861184:;
  if ((uint32_t)x[0] == 0) goto L_8604d8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[0] = x[0] + (1);
  x[5] = x[0] << 3;
  x[5] = x[5] - (x[0] << 1);
  x[5] = x[3] + x[5];
  goto L_8611ac;
L_8611a0:;
  x[3] = x[3] + (6);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8604d8;
L_8611ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] << 8);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (826))), 2); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (3))), 1); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[0] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (5))), 1); x[2] = (uint64_t)t; }
  if (!fz) goto L_8611a0;
  x[1] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[1] << 8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (828))), 2); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[1] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8611a0;
  x[0] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[0] << 8));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (830))), 2); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[0] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8611a0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (707))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (706))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (709))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (2))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (708))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (711))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (4))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (710))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (5))), &t, 1); }
  goto L_8611a0;
L_86122c:;
  x[1] = (uint32_t)(0x6ULL);
  x[5] = (uint32_t)(0x0ULL);
  x[9] = (uint32_t)((uint32_t)x[1]);
  x[8] = (uint32_t)(0x3f3fULL);
  if ((uint32_t)x[0] == 0) goto L_8604d8;
L_861240:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (832))), 2); x[7] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[6] >> ((uint32_t)x[1] & 31)));
  x[2] = (uint32_t)((uint32_t)x[2] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_861274;
L_861258:;
  if ((uint32_t)x[1] != 0) goto L_861294;
  x[3] = x[3] + (1);
  x[1] = (uint32_t)(0x6ULL);
L_861264:;
  x[5] = (uint32_t)((uint32_t)x[5] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_861240;
  return lift_x01{x[0], x[1]};
L_861274:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (712))), 2); x[2] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[1]);
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[7] & 31)));
  x[6] = (uint32_t)((uint32_t)x[7] & (uint32_t)x[6]);
  x[2] = (uint32_t)((uint32_t)x[2] << ((uint32_t)x[1] & 31));
  x[6] = (uint32_t)((uint32_t)x[6] | (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)(x[3]), &t, 1); }
  goto L_861258;
L_861294:;
  x[1] = (uint32_t)((uint32_t)x[1] + (-2));
  goto L_861264;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_FUN_00960480(uint param_1,undefined1 param_2,char *param_3,byte *param_4,long param_5) LIFT_C_LABEL("FUN_00960480");
void lift_c_FUN_00960480(uint param_1,undefined1 param_2,char *param_3,byte *param_4,long param_5)
{
  asm_860480((uint64_t)param_1, (uint64_t)param_2, (uint64_t)(uintptr_t)param_3, (uint64_t)(uintptr_t)param_4, (uint64_t)param_5, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_860480(0x860480UL, (void *)&asm_860480);
