#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z7SetItemiiib @ 0x3fe3b4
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

static lift_x01 asm_3fe3b4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[10] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
L_3fe3c4:;
  x[11] = x[9] + (x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (1522))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fe41c;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x264ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe3c4;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3fe760;
  x[10] = 0ULL;
  x[11] = x[9] + (2746);
L_3fe3f0:;
  x[12] = x[11] + (x[10] << 1);
  x[12] = x[12] + (-1224);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_3fe410;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x264ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe3f0;
  goto L_3fe760;
L_3fe410:;
  x[9] = x[9] + x[10];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (2746))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
L_3fe41c:;
  x[10] = x[10] & 0xffffffffULL;
  x[11] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2746))), 1); x[11] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 1);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_3fe470;
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[9] + (1522))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (2746))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2746))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_3fe5d4;
  x[9] = x[9] + (2746);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[9]), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3fe5dc;
  goto L_3fe760;
L_3fe470:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (1522))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (2746))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1302))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe498;
  x[10] = 0ULL;
  goto L_3fe5ac;
L_3fe498:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1304))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe4ac;
  x[10] = (uint32_t)(0x1ULL);
  goto L_3fe5ac;
L_3fe4ac:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1306))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe4c0;
  x[10] = (uint32_t)(0x2ULL);
  goto L_3fe5ac;
L_3fe4c0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1308))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe4d4;
  x[10] = (uint32_t)(0x3ULL);
  goto L_3fe5ac;
L_3fe4d4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1310))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe4e8;
  x[10] = (uint32_t)(0x4ULL);
  goto L_3fe5ac;
L_3fe4e8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1312))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe4fc;
  x[10] = (uint32_t)(0x5ULL);
  goto L_3fe5ac;
L_3fe4fc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1314))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe510;
  x[10] = (uint32_t)(0x6ULL);
  goto L_3fe5ac;
L_3fe510:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1316))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe524;
  x[10] = (uint32_t)(0x7ULL);
  goto L_3fe5ac;
L_3fe524:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1318))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe538;
  x[10] = (uint32_t)(0x8ULL);
  goto L_3fe5ac;
L_3fe538:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1320))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe54c;
  x[10] = (uint32_t)(0x9ULL);
  goto L_3fe5ac;
L_3fe54c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1322))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe560;
  x[10] = (uint32_t)(0xaULL);
  goto L_3fe5ac;
L_3fe560:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1324))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe574;
  x[10] = (uint32_t)(0xbULL);
  goto L_3fe5ac;
L_3fe574:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1326))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe588;
  x[10] = (uint32_t)(0xcULL);
  goto L_3fe5ac;
L_3fe588:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1328))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe59c;
  x[10] = (uint32_t)(0xdULL);
  goto L_3fe5ac;
L_3fe59c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1330))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe764;
  x[10] = (uint32_t)(0xeULL);
L_3fe5ac:;
  x[10] = x[10] << 1;
  x[10] = x[10] + (1302);
L_3fe5b4:;
  x[9] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (2);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x534ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if (!fz) goto L_3fe5b4;
L_3fe5d0:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (1332))), &t, 2); }
L_3fe5d4:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3fe760;
L_3fe5dc:;
  if ((((uint32_t)x[3] >> 0) & 1) == 0) goto L_3fe760;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1302))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe5f4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fe75c;
L_3fe5f4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1304))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe60c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe60c;
  x[10] = (uint32_t)(0x1ULL);
  goto L_3fe740;
L_3fe60c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1306))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe624;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe624;
  x[10] = (uint32_t)(0x2ULL);
  goto L_3fe740;
L_3fe624:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1308))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe63c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe63c;
  x[10] = (uint32_t)(0x3ULL);
  goto L_3fe740;
L_3fe63c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1310))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe654;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe654;
  x[10] = (uint32_t)(0x4ULL);
  goto L_3fe740;
L_3fe654:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1312))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe66c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe66c;
  x[10] = (uint32_t)(0x5ULL);
  goto L_3fe740;
L_3fe66c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1314))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe684;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe684;
  x[10] = (uint32_t)(0x6ULL);
  goto L_3fe740;
L_3fe684:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1316))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe69c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe69c;
  x[10] = (uint32_t)(0x7ULL);
  goto L_3fe740;
L_3fe69c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1318))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe6b4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe6b4;
  x[10] = (uint32_t)(0x8ULL);
  goto L_3fe740;
L_3fe6b4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1320))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe6cc;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe6cc;
  x[10] = (uint32_t)(0x9ULL);
  goto L_3fe740;
L_3fe6cc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1322))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe6e4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe6e4;
  x[10] = (uint32_t)(0xaULL);
  goto L_3fe740;
L_3fe6e4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1324))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe6fc;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe6fc;
  x[10] = (uint32_t)(0xbULL);
  goto L_3fe740;
L_3fe6fc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1326))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe714;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe714;
  x[10] = (uint32_t)(0xcULL);
  goto L_3fe740;
L_3fe714:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1328))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3fe72c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe72c;
  x[10] = (uint32_t)(0xdULL);
  goto L_3fe740;
L_3fe72c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1330))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[10] = (uint32_t)(0xeULL);
  x[10] = (fz) ? (uint64_t)(x[10] + 1) : (uint64_t)x[10];
L_3fe740:;
  x[9] = x[9] + (x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1300))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (-1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (1302))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if ((!fz && fn == fv)) goto L_3fe740;
L_3fe75c:;
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[9] + (1302))), &t, 2); }
L_3fe760:;
  return lift_x01{x[0], x[1]};
L_3fe764:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1332))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fe5d0;
  goto L_3fe5d4;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3fe3b4(0x3fe3b4UL, (void *)&asm_3fe3b4);
