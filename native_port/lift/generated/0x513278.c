#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z12GetEquipmentiiiPsP16partyfixdata_tagPK12ITEMINITDATA @ 0x413278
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

static lift_x01 asm_413278(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(sp + (-96)), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[21] = (uint32_t)((uint32_t)x[2]);
  x[22] = (uint32_t)((uint32_t)x[1]);
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[23];
  x[2] = (uint32_t)(0x4caULL);
  x[0] = x[3];
  x[1] = (uint32_t)(0ULL);
  x[20] = x[5];
  x[24] = x[4];
  x[19] = x[3];
  x[27] = x[8] + (-1);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[8] = (uint32_t)((uint32_t)x[22] + (-5));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4132d8;
  x[8] = (uint32_t)(0x20ULL);
  goto L_4132f4;
L_4132d8:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4132e8;
  x[8] = (uint32_t)(0x40ULL);
  goto L_4132f4;
L_4132e8:;
  x[8] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << ((uint32_t)x[22] & 31));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
L_4132f4:;
  x[10] = (uint32_t)(0xaULL);
  x[13] = x[24] + x[27] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[24] = (uint64_t)t; }
  x[26] = x[19] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = 0ULL;
  x[25] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = x[13] + (4);
  x[12] = x[13] + (3);
  x[13] = x[13] + (1);
  x[14] = x[26];
  goto L_413340;
L_41332c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[14]), &t, 2); }
  x[14] = x[14] + (2);
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
L_413334:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x264ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413408;
L_413340:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[15] = (uint64_t)t; }
  x[15] = x[15] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (1522))), 2); x[15] = (uint64_t)t; }
  if (x[15] == 0) goto L_413334;
  x[15] = x[15] + (-1);
  x[16] = x[20] + (x[15] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (24))), 1); x[16] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[16]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_413334;
  if ((uint32_t)x[22] == 0) goto L_4133a0;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_413388;
  x[17] = x[20] + (x[15] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (26))), 1); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[17]);
  { uint32_t r = (uint32_t)((uint32_t)x[16]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_413334;
L_413388:;
  x[15] = x[20] + (x[15] << 5);
  { int8_t t = 0; memcpy(&t, (const void *)((x[15] + (26))), 1); x[15] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4133d8;
  if ((((uint32_t)x[15] >> 31) & 1) == 0) goto L_4133ec;
  goto L_413334;
L_4133a0:;
  x[16] = x[20] + (x[15] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (25))), 1); x[16] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[16]) & (uint32_t)((uint32_t)x[17]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_413334;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4133c0;
  if ((((uint32_t)x[16] >> 4) & 1) != 0) goto L_413334;
L_4133c0:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4133cc;
  if ((((uint32_t)x[16] >> 6) & 1) != 0) goto L_413334;
L_4133cc:;
  x[15] = x[20] + (x[15] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (26))), 1); x[15] = (uint64_t)t; }
  goto L_4133ec;
L_4133d8:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  if ((((uint32_t)x[15] >> 6) & 1) != 0) goto L_413334;
  x[16] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[10]);
  if ((((uint32_t)x[16] >> 0) & 1) != 0) goto L_413334;
L_4133ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[16] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] & 0xffULL);
  if ((uint32_t)x[16] == 0) goto L_413400;
  if ((((uint32_t)x[15] >> 5) & 1) == 0) goto L_41332c;
  goto L_413334;
L_413400:;
  if ((((uint32_t)x[15] >> 4) & 1) == 0) goto L_41332c;
  goto L_413334;
L_413408:;
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[25] << 48)) >> 48) << 1);
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[0] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)(x[19]), &t, 2); }
  x[23] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  if ((uint32_t)x[22] == 0) goto L_413544;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4135ac;
  if ((uint32_t)x[21] == 0) goto L_4136b0;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4136f4;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_413924;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_413924;
  x[8] = (uint32_t)(0ULL);
  x[9] = x[0];
L_413450:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[11] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1302))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = x[10] + (x[11] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (1522))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1304))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1306))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1308))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1310))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1312))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1314))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1316))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1318))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1320))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1322))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1324))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1326))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1328))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413514;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1330))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_413534;
L_413514:;
  x[10] = (uint32_t)(0x1ULL);
L_413518:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = x[9] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[25] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = x[26] + (2);
  if ((fn != fv)) goto L_413450;
  goto L_413924;
L_413534:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1332))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  goto L_413518;
L_413544:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_413924;
  x[8] = (uint32_t)((uint32_t)x[21]);
  x[10] = 0x413568ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9027b2UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9027b2UL);
  switch (x[10]) { case 0x413568ULL: goto L_413568; case 0x413764ULL: goto L_413764; case 0x4137c0ULL: goto L_4137c0; case 0x413820ULL: goto L_413820; default: abort(); }  // jump table
L_413568:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_413924;
  x[8] = (uint32_t)(0ULL);
  x[9] = x[20] + (-32);
  x[10] = x[0];
L_41357c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[12] = (uint64_t)(int64_t)t; }
  x[26] = x[26] + (2);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[25] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (x[12] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (1522))), 2); x[11] = (uint64_t)(int64_t)t; }
  x[11] = x[9] + (x[11] << 5);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 2); }
  x[10] = x[10] + (2);
  if ((fn != fv)) goto L_41357c;
  goto L_413924;
L_4135ac:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_413924;
  x[8] = (uint32_t)(0ULL);
  x[9] = x[0];
L_4135bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[11] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1302))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = x[10] + (x[11] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (1522))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1304))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1306))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1308))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1310))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1312))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1314))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1316))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1318))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1320))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1322))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1324))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1326))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1328))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_413680;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1330))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4136a0;
L_413680:;
  x[10] = (uint32_t)(0x1ULL);
L_413684:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = x[9] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[25] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = x[26] + (2);
  if ((fn != fv)) goto L_4135bc;
  goto L_413924;
L_4136a0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1332))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  goto L_413684;
L_4136b0:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_413924;
  x[8] = (uint32_t)(0ULL);
  x[9] = x[20] + (-32);
  x[10] = x[0];
L_4136c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[12] = (uint64_t)(int64_t)t; }
  x[26] = x[26] + (2);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[25] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (x[12] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (1522))), 2); x[11] = (uint64_t)(int64_t)t; }
  x[11] = x[9] + (x[11] << 5);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 2); }
  x[10] = x[10] + (2);
  if ((fn != fv)) goto L_4136c4;
  goto L_413924;
L_4136f4:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_413924;
  x[9] = (uint32_t)(0x6667ULL);
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[10] = x[0];
L_41370c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[12] = (uint64_t)(int64_t)t; }
  x[26] = x[26] + (2);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[11] = x[11] + (x[12] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (1522))), 2); x[11] = (uint64_t)(int64_t)t; }
  x[11] = x[20] + (x[11] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (-28))), 2); x[12] = (uint64_t)(int64_t)t; }
  x[12] = x[12] * x[9];
  x[13] = x[12] >> 63;
  x[12] = x[12] >> 34;
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (-23))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (-24))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[12] << 0));
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[25] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 2); }
  x[10] = x[10] + (2);
  if ((fn != fv)) goto L_41370c;
  goto L_413924;
L_413764:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_413924;
  x[8] = (uint32_t)(0ULL);
  x[9] = x[0];
L_413774:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[11] = (uint64_t)(int64_t)t; }
  x[26] = x[26] + (2);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[10] = x[10] + (x[11] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1522))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[10] = x[20] + (x[10] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-21))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-22))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-24))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 1);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[12] >> 1));
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[25] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = x[9] + (2);
  if ((fn != fv)) goto L_413774;
  goto L_413924;
L_4137c0:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_413924;
  x[8] = (uint32_t)(0ULL);
  x[9] = x[0];
L_4137d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[11] = (uint64_t)(int64_t)t; }
  x[26] = x[26] + (2);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[10] = x[10] + (x[11] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1522))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[10] = x[20] + (x[10] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (-26))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-23))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[11] >> 29) & 0x3ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 1);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[11] >> 2));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[25] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = x[9] + (2);
  if ((fn != fv)) goto L_4137d0;
  goto L_413924;
L_413820:;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_413924;
  x[8] = (uint32_t)(0ULL);
  x[9] = x[0];
L_413830:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[11] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1302))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = x[10] + (x[11] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (1522))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1304))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1306))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1308))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1310))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1312))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1314))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1316))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1318))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1320))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1322))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1324))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1326))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1328))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4138f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1330))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_413914;
L_4138f4:;
  x[10] = (uint32_t)(0x1ULL);
L_4138f8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = x[9] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[25] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = x[26] + (2);
  if ((fn != fv)) goto L_413830;
  goto L_413924;
L_413914:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (1332))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  goto L_4138f8;
L_413924:;
  x[8] = (uint32_t)((uint32_t)x[23] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4139ac;
  x[9] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[10] = x[0] + (2);
  x[11] = x[19] + (4);
  goto L_413950;
L_413940:;
  { uint32_t r = (uint32_t)((uint32_t)x[16]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[12] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[9]);
  if ((((uint32_t)x[12] >> 0) & 1) != 0) goto L_4139ac;
L_413950:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[0]), 2); x[13] = (uint64_t)t; }
  x[16] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[14] = x[11];
  x[15] = x[10];
  goto L_413998;
L_413968:;
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[15] + (-2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[15]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (-2))), 2); x[17] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (-2))), &t, 2); }
  x[16] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)(x[14]), &t, 2); }
L_413984:;
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  x[15] = x[15] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[14] + (2);
  if ((fz || fn != fv)) goto L_413940;
L_413998:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[13] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_413968;
  x[13] = (uint32_t)((uint32_t)x[17]);
  goto L_413984;
L_4139ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  free((void *)x[0]);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_413278(0x413278UL, (void *)&asm_413278);
