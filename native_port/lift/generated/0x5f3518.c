#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z34SelectWindow_ItemControlSmartPhonei @ 0x4f3518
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

static lift_x01 asm_4f3518(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-192);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[17] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  x[8] = (uint32_t)(0x78ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[28] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2040ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 16), &t, 16); }
  x[19] = (uint32_t)((uint32_t)x[0]);
  x[8] = x[28] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[9] = x[8] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[24] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[19];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_4f3594;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[28] = (uint64_t)t; }
  x[8] = (uint32_t)(0x78ULL);
  x[9] = (uint32_t)(0x2040ULL);
  x[8] = x[28] + x[24] * x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
L_4f3594:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)(0x204eULL);
  x[12] = x[28] + x[24] * x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 0))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[22] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2048ULL);
  x[21] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL));
  x[9] = (uint32_t)((uint32_t)x[8] + (-2));
  x[27] = x[12] + x[10];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((sp + (24))), &t, 8); }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fc) goto L_4f36a0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (65))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[22] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f36e8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (172))), 1); x[10] = (uint64_t)t; }
  x[9] = 0ULL;
  x[11] = x[8] + (1728);
  x[12] = sp + (48);
  x[13] = (uint32_t)(0x6cULL);
  goto L_4f3640;
L_4f3614:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2058))), 1); x[16] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[16]) & (uint32_t)((uint32_t)x[13]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4f3668;
L_4f3620:;
  x[15] = (uint32_t)((uint32_t)x[10]);
L_4f3624:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (422))), 1); x[14] = (uint64_t)t; }
  x[14] = x[22] + x[14];
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (36))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[15] = (uint64_t)t; }
L_4f3634:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(((uint64_t)(int64_t)(int32_t)(uint32_t)x[15] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4f36e8;
L_4f3640:;
  x[16] = x[9] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[16] << 0))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[12] + (x[16] << 0))), &t, 8); }
  if (x[14] == 0) goto L_4f3634;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (423))), 1); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_4f3614;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] != 0) goto L_4f3614;
  x[15] = (uint32_t)(0ULL);
  goto L_4f3624;
L_4f3668:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] == 0) goto L_4f3620;
  if ((uint32_t)x[15] != 0) goto L_4f3620;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (2094))), 2); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f368c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (2054))), 2); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] != 0) goto L_4f3620;
  goto L_4f3698;
L_4f368c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (104))), 4); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f3620;
L_4f3698:;
  x[15] = (uint32_t)(0x1ULL);
  goto L_4f3624;
L_4f36a0:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f36b0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f36e8;
L_4f36b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (11))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4f3730;
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[20] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (66))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[22] + (68))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] >> 2) & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (65))), &t, 1); }
  if ((fn != fv)) goto L_4f3760;
  x[1] = x[8] + (1760);
  goto L_4f3754;
L_4f36e8:;
  x[20] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (172))), 1); x[23] = (uint64_t)t; }
  if ((((uint32_t)x[23] >> 0) & 1) != 0) goto L_4f3768;
L_4f36f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (11))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4f3710;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (2300))), 4); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f3768;
  x[1] = x[28] + (1760);
  goto L_4f3720;
L_4f3710:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (2296))), 4); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f3768;
  x[1] = x[28] + (1728);
L_4f3720:;
  x[2] = x[20] << 3;
  x[0] = sp + (48);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_4f3768;
L_4f3730:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[20] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (66))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[22] + (68))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] >> 2) & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (65))), &t, 1); }
  if ((fn != fv)) goto L_4f3760;
  x[1] = x[8] + (1728);
L_4f3754:;
  x[2] = x[20] << 3;
  x[0] = sp + (48);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_4f3760:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (172))), 1); x[23] = (uint64_t)t; }
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_4f36f4;
L_4f3768:;
  x[8] = (uint32_t)(0x78ULL);
  x[8] = x[28] + x[24] * x[8];
  x[9] = (uint32_t)(0x2020ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_4f379c;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[28] = (uint64_t)t; }
  x[8] = (uint32_t)(0x78ULL);
  x[9] = (uint32_t)(0x2020ULL);
  x[8] = x[28] + x[24] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
L_4f379c:;
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4f397c;
  x[8] = (uint32_t)(0x78ULL);
  x[8] = x[28] + x[24] * x[8];
  x[9] = (uint32_t)(0x204eULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4f397c;
  x[9] = (uint32_t)(0x2048ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f381c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4f381c;
  { int32_t t = 0; memcpy(&t, (const void *)((x[12] + (2300))), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f381c;
  x[11] = 0ULL;
  x[12] = x[12] + (1760);
L_4f37f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 3))), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (2016))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4f3814;
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f37f4;
  goto L_4f381c;
L_4f3814:;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (3))), &t, 1); }
L_4f381c:;
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_4f3858;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)(0x204bULL);
  x[8] = x[10] + x[24] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2300))), 4); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[21] >> 12) & 1) != 0) goto L_4f3894;
  x[11] = (uint32_t)((uint32_t)x[21] & 0xffffULL);
  if ((((uint32_t)x[11] >> 14) & 1) != 0) goto L_4f389c;
  x[12] = (uint32_t)(0xa000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4f38a0;
  goto L_4f397c;
L_4f3858:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f386c;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fd0UL)), &t, 1); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4f386c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)(0ULL);
  x[8] = x[8] + x[24] * x[9];
  x[9] = (uint32_t)(0x204bULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f25ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z26Judge_MoveCursolSmartPhonetsi
  x[21] = (uint32_t)((uint32_t)x[0]);
  goto L_4f38d0;
L_4f3894:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  goto L_4f38a0;
L_4f389c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_4f38a0:;
  x[23] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[23] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  x[21] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0ULL);
  if ((fz || fn != fv)) goto L_4f38dc;
L_4f38d0:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[21]);
  if (fz) goto L_4f397c;
L_4f38dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x78ULL);
  x[10] = x[24] * x[10];
  x[11] = (uint32_t)(0x2040ULL);
  x[12] = (uint32_t)(0x4ULL);
  x[9] = x[9] + x[10];
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (x[11] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[11] = x[9] + x[10];
  x[10] = (uint32_t)(0x204eULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f3940;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f3940;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  x[13] = sp + (48);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[10]));
  x[12] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[12]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[12] << 3))), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f3958;
L_4f3940:;
  x[9] = (uint32_t)(0x2048ULL);
  x[9] = x[11] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (3))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2296))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
L_4f3958:;
  x[11] = (uint32_t)(0x78ULL);
  x[12] = (uint32_t)(0x2048ULL);
  x[9] = x[9] + x[24] * x[11];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + x[12];
  if ((fn == fv)) goto L_4f3afc;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (11))), &t, 1); }
  goto L_4f3980;
L_4f397c:;
  x[8] = (uint32_t)(0ULL);
L_4f3980:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x78ULL);
  x[12] = (uint32_t)(0x204bULL);
  x[10] = x[11] + x[24] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[12] << 0))), 1); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2296))), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)(0x2048ULL);
  x[10] = x[10] + x[14];
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4f39b8;
  x[11] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 3);
  x[11] = x[11] + (1728);
  goto L_4f39c8;
L_4f39b8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (2296))), 4); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[11] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  x[11] = x[11] + (1760);
L_4f39c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (11))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f39e8;
  x[10] = (uint32_t)(0x1b37ULL);
  x[11] = (uint32_t)(0x3cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 1); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[9] + (6816))), &t, 8); }
L_4f39e8:;
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((uint32_t)x[8] == 0) goto L_4f3a18;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (4012))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (4020))), 2); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)(0xcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fa8UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fb0UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fb8UL)), &t, 2); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4f3a18:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (256))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[0] = (uint64_t)t; }
  x[3] = sp + (44);
  x[4] = sp + (40);
  x[5] = sp + (36);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (40))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (4012))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (1996))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[9] >> 10));
  x[10] = (uint32_t)(0x78ULL);
  x[10] = x[8] + x[24] * x[10];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (4020))), &t, 2); }
  x[9] = (uint32_t)(0x2020ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_4f3be8;
  x[9] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[24] * x[9];
  x[9] = (uint32_t)(0x204eULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4f3be8;
  x[2] = sp + (48);
  x[0] = (uint32_t)((uint32_t)x[19]);
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f2f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15selectItemuUseriiPP11CHAR_ACTION
  if ((((uint32_t)x[0] >> 31) & 1) == 0) goto L_4f3be8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  if ((uint32_t)x[8] == 0) goto L_4f3abc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (420))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f3b08;
L_4f3abc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8200))), 8); x[23] = (uint64_t)t; }
  if (x[23] != 0) goto L_4f3b48;
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f3b44;
  x[9] = 0ULL;
  x[10] = x[10] + (1728);
L_4f3adc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4f3b48;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f3adc;
  goto L_4f3b44;
L_4f3afc:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (11))), &t, 1); }
  goto L_4f3980;
L_4f3b08:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8200))), 8); x[23] = (uint64_t)t; }
  if (x[23] != 0) goto L_4f3b48;
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f3b44;
  x[9] = 0ULL;
  x[10] = x[10] + (1728);
L_4f3b28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (2016))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4f3b48;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f3b28;
L_4f3b44:;
  x[23] = 0ULL;
L_4f3b48:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (421))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)(0x204bULL);
  x[8] = x[8] + x[24] * x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (421))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[3] = sp + (44);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fdcUL)), &t, 2); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[9] + (8200))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (256))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[0] = (uint64_t)t; }
  x[4] = sp + (40);
  x[5] = sp + (36);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (40))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (4012))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (1996))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x2ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[8] >> 10));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (4020))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fa4UL)), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if (!fz) goto L_4f3be8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x204eULL);
  x[8] = x[8] + x[24] * x[9];
  x[9] = (uint32_t)(0xbULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
L_4f3be8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[24] * x[9];
  x[9] = (uint32_t)(0x204eULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[21] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4f3d04;
  x[10] = (uint32_t)(0x2048ULL);
  x[8] = x[8] + x[10];
  if ((uint32_t)x[9] == 0) goto L_4f3cc4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[22]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (7))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (7))), &t, 1); }
  if (!fz) goto L_4f3d04;
  x[0] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e9470UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Delete_ChildWindowi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[24] * x[9];
  x[9] = (uint32_t)(0x204eULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f3d04;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x358a4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z24NeoUseItemInterFaceClosev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)(0x3000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6592))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6952))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ff8UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4f3c88;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10ItemUseEndi
L_4f3c88:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[22] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1aULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51f74UL)), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[19] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if (x[19] != 0) goto L_4f3cb8;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[22]), &t, 8); }
L_4f3cb8:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327c18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager15CloseBattleMenuEv
  goto L_4f3d04;
L_4f3cc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (7))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)(0x2050ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (7))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[10] = x[8] + x[24] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f3d04;
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x204eULL);
  x[8] = x[8] + x[24] * x[9];
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
L_4f3d04:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520b8UL)), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x78ULL);
  x[12] = (uint32_t)(0x2038ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (24));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc520b8UL)), &t, 4); }
  x[8] = (uint32_t)(0x203aULL);
  x[9] = (uint32_t)(0x204eULL);
  x[10] = x[10] + x[24] * x[11];
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[12] << 0))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2048ULL);
  x[19] = x[21] + (1216);
  x[21] = (uint32_t)((uint32_t)x[11] + (6));
  x[22] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[10] + x[12];
  if (fz) goto L_4f3d5c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f3d74;
L_4f3d5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_4f3dfc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f3d80;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f3d80;
L_4f3d74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f3f2c;
L_4f3d80:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[3] = (uint32_t)(0x59ULL);
  x[4] = (uint32_t)(0xbULL);
  x[2] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[8] * (uint32_t)x[9]);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e9b60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12CursorBoxOutPmiiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[3] = sp + (44);
  x[4] = sp + (40);
  x[5] = sp + (36);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8200))), 8); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1996))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (310))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (40))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)(0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[2] = (uint32_t)((uint32_t)x[10] - (uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[6] = (uint32_t)(0x64ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e83b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_SystemIcon2Pmiiiiii
  goto L_4f3f2c;
L_4f3dfc:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f3e6c;
  x[20] = (uint32_t)((uint32_t)x[20]);
  x[23] = sp + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_4f3e2c;
L_4f3e14:;
  x[23] = x[23] + (8);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[20] = (uint64_t)r; }
  x[22] = (uint32_t)((uint32_t)x[22] + (24));
  if (fz) goto L_4f3e6c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4f3e14;
L_4f3e2c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2016))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4f3e14;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (256))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[0] = (uint64_t)t; }
  x[3] = sp + (44);
  x[4] = sp + (40);
  x[5] = sp + (36);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  x[3] = (uint32_t)(0x59ULL);
  x[4] = (uint32_t)(0xbULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e9b60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12CursorBoxOutPmiiii
  goto L_4f3e14;
L_4f3e6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fd0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (116))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4f3f20;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[22] = (uint64_t)t; }
  x[21] = (uint32_t)(0x6e0ULL);
  goto L_4f3eb4;
L_4f3e8c:;
  x[27] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_4f3f08;
L_4f3e9c:;
  x[8] = x[20] + x[21];
  x[21] = x[21] + (8);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x700ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[8] + (564))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[8] + (568))), &t, 4); }
  if (fz) goto L_4f3f20;
L_4f3eb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_4f3e8c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[0] = (uint64_t)t; }
  x[3] = sp + (44);
  x[4] = sp + (40);
  x[5] = sp + (36);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1996))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (310))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (40))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[27] = (uint32_t)((uint32_t)x[10] - (uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4f3e9c;
L_4f3f08:;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
  goto L_4f3e9c;
L_4f3f20:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fd0UL)), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4f3f2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2020ULL);
  x[9] = x[8] + x[24] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_4f40d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2dc0UL)), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x78ULL);
  x[11] = x[8] + x[24] * x[11];
  x[8] = (uint32_t)(0x204eULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 2); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (18))), 2); x[20] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x179ULL);
  x[8] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[22] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] + (-2));
  x[12] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x2048ULL);
  x[21] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[10] = x[11] + x[10];
  if (!fc) goto L_4f3fbc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4f3ff0;
  x[10] = (uint64_t)(int64_t)(int8_t)(uint32_t)x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x911cd0UL) + (x[10] << 2))), 4); x[19] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x911cd0UL);
  if (!fz) goto L_4f3ffc;
  goto L_4f40d4;
L_4f3fbc:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f3fcc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f40d4;
L_4f3fcc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x800000ULL);
  if ((((uint32_t)x[11] >> 2) & 1) != 0) goto L_4f4068;
  x[1] = (uint32_t)((uint32_t)x[8] + (9));
  x[8] = (uint32_t)(0x18aULL);
  x[3] = (uint32_t)(0x6fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  goto L_4f4090;
L_4f3ff0:;
  x[19] = (uint32_t)(0x6eULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f40d4;
L_4f3ffc:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x17aULL);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[21]));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[22]));
  x[0] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[2] = (uint32_t)((uint32_t)x[0] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0));
  x[3] = (uint32_t)((uint32_t)x[20] + (14));
  x[8] = (uint32_t)((uint32_t)x[8] + (9));
  x[9] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34c824UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z27ExplanationBoxOutSmartPhoneiiii
  x[8] = (uint32_t)(0x8080ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  x[9] = (uint32_t)(0x18aULL);
  x[0] = 0ULL;
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[3] = (uint32_t)((uint32_t)x[19]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z13BtlMessageOutPmssisssssi
  goto L_4f40d4;
L_4f4068:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (11))), 1); x[10] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (9));
  if ((uint32_t)x[10] == 0) goto L_4f4084;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  x[8] = (uint32_t)(0x18aULL);
  x[3] = (uint32_t)(0x73ULL);
  goto L_4f4090;
L_4f4084:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  x[8] = (uint32_t)(0x18aULL);
  x[3] = (uint32_t)(0x70ULL);
L_4f4090:;
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z13BtlMessageOutPmssisssssi
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x17aULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[21]));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[22]));
  x[0] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  x[2] = (uint32_t)((uint32_t)x[0] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  x[3] = (uint32_t)((uint32_t)x[20] + (14));
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34c824UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z27ExplanationBoxOutSmartPhoneiiii
L_4f40d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f4108;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_4f4108:;
  abort();
  x[21] = x[0];
  x[0] = x[19];
  goto L_4f4120;
L_4f4120:;
  lift_delete((void *)x[0]);
  x[0] = x[21];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4f3518(0x4f3518UL, (void *)&asm_4f3518);
