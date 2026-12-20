#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap12ScenarioInitEi @ 0x4cf618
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

static lift_x01 asm_4cf618(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (1515))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac23f0UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 1); x[8] = (uint64_t)t; }
  x[9] = x[10] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3);
  x[9] = x[12] + x[9];
  x[12] = (uint32_t)(0x1229ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  x[12] = x[11] + x[12];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[9] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_4cf810;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4cf68c;
  if ((uint32_t)x[8] != 0) goto L_4cf6a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  if (x[13] == 0) goto L_4cf760;
  { int8_t t = 0; memcpy(&t, (const void *)((x[13] + (154))), 1); x[14] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[14] >> 31) & 1) == 0) goto L_4cf768;
  goto L_4cf6a8;
L_4cf68c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_4cf69c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (128))), 1); x[12] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 4) & 1) != 0) goto L_4cf6a8;
L_4cf69c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (134))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] | 0x40ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (134))), &t, 1); }
L_4cf6a8:;
  if ((uint32_t)x[10] == 0) goto L_4cf780;
L_4cf6ac:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4cf6e4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4cf704;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4cf730;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4cf6d4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (128))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 5) & 1) != 0) goto L_4cf780;
L_4cf6d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (134))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (134))), &t, 1); }
  goto L_4cf780;
L_4cf6e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4cf6f4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (128))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 3) & 1) != 0) goto L_4cf780;
L_4cf6f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (134))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] | 0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (134))), &t, 1); }
  goto L_4cf780;
L_4cf704:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4cf714;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (129))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 4) & 1) != 0) goto L_4cf780;
L_4cf714:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (151))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (135))), 1); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] | 0x8ULL);
  x[12] = (uint32_t)((uint32_t)x[12] | 0x40ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (151))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (135))), &t, 1); }
  goto L_4cf780;
L_4cf730:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4cf780;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4cf780;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4cf750;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (127))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 3) & 1) != 0) goto L_4cf780;
L_4cf750:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (133))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] | 0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (133))), &t, 1); }
  goto L_4cf780;
L_4cf760:;
  x[14] = (uint32_t)(0x9aULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[14] = (uint64_t)t; }
L_4cf768:;
  x[14] = (uint32_t)((uint32_t)x[14] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (154))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (364))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (2))), &t, 1); }
  if ((uint32_t)x[10] != 0) goto L_4cf6ac;
L_4cf780:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2d90UL)), 8); x[11] = (uint64_t)t; }
  x[10] = 0ULL;
  x[12] = (uint32_t)(0x1ULL);
  goto L_4cf7a0;
L_4cf794:;
  x[10] = x[10] + (10);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x294ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4cf810;
L_4cf7a0:;
  x[13] = x[11] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] == 0) goto L_4cf794;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  if (x[13] == 0) goto L_4cf794;
  x[13] = x[13] + (1);
  x[14] = x[16] >> 3;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 0))), 1); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] & 0x7ULL);
  x[16] = (uint32_t)((uint32_t)x[12] << ((uint32_t)x[16] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[16]) & (uint32_t)((uint32_t)x[15]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4cf794;
  x[17] = x[11] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (2))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4cf794;
  x[15] = (uint32_t)((uint32_t)x[15] & ~(uint32_t)x[16]);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[13] + (x[14] << 0))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 2); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_4cf794;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[14] = (uint64_t)t; }
  x[14] = x[14] + (x[13] >> 3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1))), 1); x[15] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] & 0x7ULL);
  x[13] = (uint32_t)((uint32_t)x[12] << ((uint32_t)x[13] & 31));
  x[13] = (uint32_t)((uint32_t)x[15] | (uint32_t)x[13]);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (1))), &t, 1); }
  goto L_4cf794;
L_4cf810:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4028UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[8] != 0) goto L_4cf83c;
  goto L_4cf84c;
L_4cf828:;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (24);
  if (fz) goto L_4cf8c4;
  if ((uint32_t)x[8] == 0) goto L_4cf84c;
L_4cf83c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (1))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fz) ? 1ULL : 0ULL);
  goto L_4cf850;
L_4cf84c:;
  x[14] = (uint32_t)(0ULL);
L_4cf850:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (10))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[11] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (3))), &t, 1); }
  if ((uint32_t)x[13] == 0) goto L_4cf828;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4cf828;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 8); x[14] = (uint64_t)t; }
  x[14] = x[14] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (-2))), 2); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] != 0) goto L_4cf88c;
L_4cf878:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[13] = (uint32_t)x[13];
  x[14] = x[14] + (4);
  if (fz) goto L_4cf828;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (-2))), 2); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_4cf878;
L_4cf88c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[16] = (uint64_t)t; }
  if (x[16] == 0) goto L_4cf878;
  x[16] = x[16] + (x[15] >> 3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (1))), 1); x[16] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] & 0x7ULL);
  x[15] = (uint32_t)((uint32_t)x[12] << ((uint32_t)x[15] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[15]) & (uint32_t)((uint32_t)x[16]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4cf878;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[11] + (3))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_4cf878;
  goto L_4cf828;
L_4cf8c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4cf8d4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (128))), 1); x[8] = (uint64_t)t; }
  x[8] = (x[8] >> 6) & 0x1ULL;
L_4cf8d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d50UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac24a8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (8))), &t, 8); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4cf618(0x4cf618UL, (void *)&asm_4cf618);
