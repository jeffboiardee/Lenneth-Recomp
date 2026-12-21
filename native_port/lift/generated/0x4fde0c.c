#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18SetBattleParamateriP9PARTYDATAPK12ITEMINITDATAb @ 0x3fde0c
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

static lift_x01 asm_3fde0c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  x[8] = (uint32_t)(0xecULL);
  x[8] = x[1] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[8] = x[8] + (-236);
  if ((((uint32_t)x[3] >> 0) & 1) == 0) goto L_3fdec8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffffULL);
  x[9] = x[2] + (x[11] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-4))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (159))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (157))), &t, 2); }
  if (x[11] == 0) goto L_3fde7c;
  if ((((uint32_t)x[10] >> 5) & 1) != 0) goto L_3fde4c;
  x[9] = (uint32_t)(0ULL);
  if ((((uint32_t)x[10] >> 6) & 1) != 0) goto L_3fde58;
  goto L_3fde68;
L_3fde4c:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (157))), &t, 1); }
  if ((((uint32_t)x[10] >> 6) & 1) == 0) goto L_3fde68;
L_3fde58:;
  x[11] = x[8] + x[9];
  x[12] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (157))), &t, 1); }
L_3fde68:;
  if ((((uint32_t)x[10] >> 7) & 1) == 0) goto L_3fde78;
  x[9] = x[8] + x[9];
  x[10] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (157))), &t, 1); }
L_3fde78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (157))), 1); x[9] = (uint64_t)t; }
L_3fde7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (155))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fdec8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (158))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fdec8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (159))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fdec8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (155))), &t, 1); }
  if (!fz) goto L_3fdec4;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[11]);
  if (!fz) goto L_3fdec4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10]);
  if (fz) goto L_3fdec8;
L_3fdec4:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (155))), &t, 1); }
L_3fdec8:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fdf24;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[9] = (uint64_t)t; }
  x[11] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  if (x[9] == 0) goto L_3fdef8;
  x[9] = x[2] + (x[9] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 1); x[12] = (uint64_t)t; }
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (156)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (156);
  if ((((uint32_t)x[12] >> 5) & 1) != 0) goto L_3fe394;
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_3fdf04;
  goto L_3fdf10;
L_3fdef8:;
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (156)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (156);
  if ((((uint32_t)x[10] >> 2) & 1) == 0) goto L_3fdf10;
L_3fdf04:;
  x[12] = (uint32_t)(0xecULL);
  x[11] = x[1] + x[11] * x[12];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[11] + (-86))), &t, 4); }
L_3fdf10:;
  x[11] = (uint32_t)(0x1ULL);
L_3fdf14:;
  x[12] = (uint32_t)(0xfaULL);
  x[10] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 1); }
L_3fdf24:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (132))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xc8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x34ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11] * (uint32_t)x[12]);
  if (fz) goto L_3fdf4c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x34ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fdf70;
L_3fdf4c:;
  x[11] = (uint32_t)((uint32_t)x[10] << 4);
  x[12] = (uint32_t)(0x851fULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 37);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
L_3fdf70:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x35ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fdf84;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x35ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fdfa8;
L_3fdf84:;
  x[11] = (uint32_t)(0x1eULL);
  x[12] = (uint32_t)(0x851fULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[11] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 37);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
L_3fdfa8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (172))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x5f90ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x10000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (176))), &t, 4); }
  if ((fz || fn != fv)) goto L_3fdfcc;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (172))), &t, 4); }
L_3fdfcc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (135))), 1); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (139))), 1); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (129))), 1); x[16] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[15] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[15]);
  x[17] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[17]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (130))), 1); x[0] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1eULL);
  x[12] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12] * (uint32_t)x[13]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (142))), 1); x[10] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (136))), 1); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (141))), 1); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[1] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (137))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[16] << 1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (138))), 1); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 1));
  x[16] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[16]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 1); x[17] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[14] = (uint32_t)(0x270fULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[17] * (uint32_t)x[13]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[14]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[14]));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[14]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[14]));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (180))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (182))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[8] + (184))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (186))), &t, 2); }
  if (x[10] == 0) goto L_3fe090;
  x[12] = x[2] + (x[10] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (-28))), 2); x[14] = (uint32_t)(int32_t)t; }
  goto L_3fe094;
L_3fe090:;
  x[14] = (uint32_t)(0ULL);
L_3fe094:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 1); x[12] = (uint64_t)t; }
  x[16] = (uint32_t)(0xb6ULL);
  x[17] = (uint32_t)(0xb4ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0x2ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[16] = (fz) ? (uint64_t)x[17] : (uint64_t)(x[16]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[16] << 0))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[16]);
  if (!fz) goto L_3fe0e0;
L_3fe0b8:;
  x[16] = (uint32_t)(0x1eULL);
  x[17] = (uint32_t)(0x851fULL);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[16] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[16]);
  x[16] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[16] * (int64_t)(int32_t)(uint32_t)x[17]);
  x[17] = x[16] >> 63;
  x[16] = (uint64_t)((int64_t)x[16] >> 37);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17]);
  x[14] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[14]);
  goto L_3fe0fc;
L_3fe0e0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fe0b8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[16] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (-47));
  x[16] = (uint32_t)((uint32_t)x[16] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3fe0b8;
L_3fe0fc:;
  x[17] = (uint32_t)(0x7d00ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[16] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[17]));
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (188))), &t, 4); }
  x[14] = x[2] + (-32);
  if (x[16] == 0) goto L_3fe2ec;
  x[17] = x[14] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[17] = (uint64_t)(int64_t)t; }
  if (x[17] == 0) goto L_3fe134;
L_3fe128:;
  x[0] = x[14] + (x[17] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
L_3fe134:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 2); x[0] = (uint64_t)(int64_t)t; }
  if (x[0] == 0) goto L_3fe148;
  x[3] = x[14] + (x[0] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
L_3fe148:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 2); x[3] = (uint64_t)(int64_t)t; }
  if (x[3] == 0) goto L_3fe15c;
  x[3] = x[14] + (x[3] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
L_3fe15c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 2); x[3] = (uint64_t)(int64_t)t; }
  if (x[3] == 0) goto L_3fe170;
  x[3] = x[14] + (x[3] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
L_3fe170:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[3] = (uint64_t)(int64_t)t; }
  if (x[3] == 0) goto L_3fe184;
  x[3] = x[14] + (x[3] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
L_3fe184:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (143))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (140))), 1); x[5] = (uint64_t)t; }
  x[4] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3] * (uint32_t)x[4]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[5] * (uint32_t)x[6]);
  if (fz) goto L_3fe1b0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe1d4;
L_3fe1b0:;
  x[3] = (uint32_t)(0x1eULL);
  x[4] = (uint32_t)(0x851fULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[3] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[3]);
  x[3] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[3] * (int64_t)(int32_t)(uint32_t)x[4]);
  x[4] = x[3] >> 63;
  x[3] = (uint64_t)((int64_t)x[3] >> 37);
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[4]);
  x[1] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
L_3fe1d4:;
  x[3] = (uint32_t)(0x7d00ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[3]));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (192))), &t, 4); }
  if ((uint32_t)x[16] == 0) goto L_3fe2fc;
  x[1] = x[14] + (x[16] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (9))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[17] == 0) goto L_3fe200;
L_3fe1f4:;
  x[3] = x[14] + (x[17] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (9))), 1); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
L_3fe200:;
  if ((uint32_t)x[0] == 0) goto L_3fe210;
  x[3] = x[14] + (x[0] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (9))), 1); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
L_3fe210:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 2); x[3] = (uint64_t)(int64_t)t; }
  if (x[3] == 0) goto L_3fe224;
  x[3] = x[14] + (x[3] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (9))), 1); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
L_3fe224:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 2); x[3] = (uint64_t)(int64_t)t; }
  if (x[3] == 0) goto L_3fe238;
  x[3] = x[14] + (x[3] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (9))), 1); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
L_3fe238:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[3] = (uint64_t)(int64_t)t; }
  if (x[3] == 0) goto L_3fe24c;
  x[3] = x[14] + (x[3] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (9))), 1); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
L_3fe24c:;
  x[3] = (uint32_t)(0x270fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[3]));
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (196))), &t, 2); }
  if ((uint32_t)x[16] == 0) goto L_3fe270;
  x[16] = x[14] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_3fe270:;
  if ((uint32_t)x[17] == 0) goto L_3fe280;
  x[16] = x[14] + (x[17] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_3fe280:;
  if ((uint32_t)x[0] == 0) goto L_3fe290;
  x[16] = x[14] + (x[0] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_3fe290:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 2); x[16] = (uint64_t)(int64_t)t; }
  if (x[16] == 0) goto L_3fe2a4;
  x[16] = x[14] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_3fe2a4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 2); x[16] = (uint64_t)(int64_t)t; }
  if (x[16] == 0) goto L_3fe2b8;
  x[16] = x[14] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_3fe2b8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[16] = (uint64_t)(int64_t)t; }
  if (x[16] == 0) goto L_3fe2cc;
  x[14] = x[14] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
L_3fe2cc:;
  x[14] = (uint32_t)(0x270fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[8] + (198))), &t, 2); }
  if ((uint32_t)x[10] == 0) goto L_3fe308;
  x[15] = x[2] + (x[10] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (-26))), 2); x[15] = (uint32_t)(int32_t)t; }
  goto L_3fe30c;
L_3fe2ec:;
  x[1] = (uint32_t)(0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[17] = (uint64_t)(int64_t)t; }
  if (x[17] != 0) goto L_3fe128;
  goto L_3fe134;
L_3fe2fc:;
  x[1] = (uint32_t)(0ULL);
  if ((uint32_t)x[17] != 0) goto L_3fe1f4;
  goto L_3fe200;
L_3fe308:;
  x[15] = (uint32_t)(0ULL);
L_3fe30c:;
  x[16] = (uint32_t)((uint32_t)x[11] & 0x8000ULL);
  x[13] = (uint32_t)((uint32_t)x[15] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[13] << 0));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[16] >> 15));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[14]));
  x[11] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[11] << 48)) >> 49));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (200))), &t, 2); }
  if ((uint32_t)x[10] == 0) goto L_3fe33c;
  if ((((uint32_t)x[12] >> 1) & 1) == 0) goto L_3fe33c;
  x[10] = x[2] + (x[10] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (-28))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
L_3fe33c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (145))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 2));
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  if (fz) goto L_3fe35c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fe380;
L_3fe35c:;
  x[10] = (uint32_t)(0x1eULL);
  x[11] = (uint32_t)(0x851fULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 37);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
L_3fe380:;
  x[10] = (uint32_t)(0x270fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (202))), &t, 2); }
  return lift_x01{x[0], x[1]};
L_3fe394:;
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_3fe3a0;
  x[11] = (uint32_t)(0x4ULL);
  goto L_3fdf14;
L_3fe3a0:;
  x[12] = (uint32_t)(0xecULL);
  x[11] = x[1] + x[11] * x[12];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[11] + (-86))), &t, 4); }
  x[11] = (uint32_t)(0x4ULL);
  goto L_3fdf14;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void SetBattleParamater(int param_1,PARTYDATA *param_2,ITEMINITDATA *param_3,bool param_4)
{
  asm_3fde0c((uint64_t)param_1, (uint64_t)(uintptr_t)param_2, (uint64_t)(uintptr_t)param_3, (uint64_t)param_4, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3fde0c(0x3fde0cUL, (void *)&asm_3fde0c);
