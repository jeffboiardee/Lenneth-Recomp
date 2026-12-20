#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN17XpTexClutMgr_Impl10setTexClutEPN8xpLibgpu9xpDrawEnvEi13XP_COLOR_MODEbPKjPKvjj @ 0x3e8018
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

static lift_x01 asm_3e8018(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-224);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  x[29] = sp + (208);
  x[17] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (40))), 8); x[9] = (uint64_t)t; }
  x[26] = x[6];
  x[6] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  if ((fc && !fz)) goto L_3e8f5c;
  x[25] = x[1];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[3]);
  x[12] = 0x3e80a4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e982eUL) + (x[10] << 1))), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[21] = (uint32_t)((uint32_t)x[7]);
  x[8] = (uint32_t)((uint32_t)x[2]);
  x[23] = x[0];
  x[30] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(((uint32_t)x[2] & 0x3fULL) << 4);
  x[2] = (uint32_t)(((uint32_t)x[2] >> 6) & 0x1ffULL);
  x[28] = (uint32_t)((uint32_t)x[9] & 0x1fULL);
  x[9] = (uint32_t)(0x100ULL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x8e982eUL);
  switch (x[12]) { case 0x3e80a4ULL: goto L_3e80a4; case 0x3e80dcULL: goto L_3e80dc; case 0x3e8114ULL: goto L_3e8114; case 0x3e8150ULL: goto L_3e8150; case 0x3e8f5cULL: goto L_3e8f5c; default: abort(); }  // jump table
L_3e80a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (26))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e8138;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (18))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (22))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (24))), 2); x[30] = (uint64_t)t; }
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int64_t)(uint32_t)x[9] >> 2));
  x[14] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 2));
  x[9] = (uint32_t)(0x300ULL);
  goto L_3e8150;
L_3e80dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)(0xf0ULL);
  x[11] = (uint32_t)(0xd0ULL);
  x[30] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0x200ULL);
  x[28] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[28]));
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[2] = (uint32_t)(0x3fULL);
  goto L_3e8150;
L_3e8114:;
  x[30] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0x100ULL);
  x[1] = (uint32_t)(0xd0ULL);
  x[2] = (uint32_t)(0x3eULL);
  x[6] = (uint32_t)(0x1ULL);
  goto L_3e8150;
L_3e8138:;
  x[30] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
L_3e8150:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 1); x[8] = (uint64_t)t; }
  x[16] = (uint32_t)(0xa810ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((sp + (104))), &t, 8); }
  x[10] = (uint32_t)(0x4c18ULL);
  x[12] = (uint32_t)((uint32_t)x[1] >> 4);
  x[14] = x[23] + ((uint64_t)(uint32_t)(uint32_t)x[2] << 4);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | 0xc0000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xf0000ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0x7fc0ULL) | (((uint32_t)x[2] << 6) & 0x7fc0ULL));
  x[27] = x[14] + x[16];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (16))), 4); x[22] = (uint64_t)t; }
  x[0] = x[23] + x[10];
  x[10] = (uint32_t)((uint32_t)x[12] << 16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[19] = (uint64_t)t; }
  x[11] = (uint32_t)(0xc808ULL);
  x[15] = (uint32_t)(0xa808ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[8] << 14));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xc0000ULL);
  x[13] = (uint32_t)((uint32_t)x[4] & 0x1ULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0xc0000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  x[11] = x[23] + x[11];
  x[24] = x[14] + x[15];
  x[10] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[13] << 7));
  x[12] = (uint32_t)(0x1389ULL);
L_3e81b4:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e81e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e8300;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  if (fz) goto L_3e81e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[13];
  if (!fz) goto L_3e81b4;
L_3e81e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 8); x[19] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e81f8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e86c4;
L_3e81f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x200ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[19]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[19]) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb25ee8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[12] = (uint64_t)t; }
  x[10] = x[10] + (1);
  x[12] = (x[12] & ~0xfffffffffffffc00ULL) | ((x[10] << 10) & 0xfffffffffffffc00ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb25ee8UL)), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[19] + (32))), &t, 8); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xb25000UL);
  if (fz) goto L_3e82ec;
  x[10] = (uint32_t)((uint32_t)x[9] >> 8);
  if (x[5] == 0) goto L_3e828c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = 0ULL;
  x[9] = x[9] << 8;
  x[11] = x[19] + (52);
  if ((uint32_t)x[10] != 0) goto L_3e8270;
L_3e8250:;
  x[12] = (uint32_t)(0x10ULL);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3e82ec;
L_3e825c:;
  x[12] = x[8] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (x[12] << 0))), 4); x[13] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (x[12] << 0))), &t, 4); }
  if ((uint32_t)x[10] == 0) goto L_3e8250;
L_3e8270:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0x10ULL);
  if (fz) goto L_3e8280;
  x[12] = x[9];
L_3e8280:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3e825c;
  goto L_3e82ec;
L_3e828c:;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
  x[0] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((sp + (36))), &t, 4); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((sp + (72))), &t, 8); }
  if ((uint32_t)x[10] == 0) goto L_3e82b8;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e82b8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[0] = (uint32_t)((uint32_t)x[9] << 8);
L_3e82b8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[5] = x[19] + (52);
  x[4] = (uint32_t)((uint32_t)x[4] & 0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam11storeClut32EiiibbPj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[30] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[7] = (uint64_t)t; }
L_3e82ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[27]), &t, 8); }
L_3e8300:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (49))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e8310;
  x[8] = (uint32_t)(0x1ULL);
  goto L_3e831c;
L_3e8310:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (180))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
L_3e831c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[6] | (uint32_t)x[8]);
  x[8] = (uint32_t)(0x2ULL);
  x[24] = x[23] + ((uint64_t)(uint32_t)(uint32_t)x[28] << 4);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 8) & 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e83b0;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3e83b0;
  x[8] = (uint32_t)(0x4820ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 8); x[27] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4818ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  x[8] = x[24] + x[8];
  x[10] = (uint32_t)(0x1389ULL);
L_3e836c:;
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e846c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (56))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e8394;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (64))), 8); x[11] = (uint64_t)t; }
  if (x[11] != 0) goto L_3e8394;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (72))), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e86b8;
L_3e8394:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  if (fz) goto L_3e846c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[11];
  if (!fz) goto L_3e836c;
  goto L_3e846c;
L_3e83b0:;
  x[10] = (uint32_t)(0x4820ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xf0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (x[10] << 0))), 8); x[27] = (uint64_t)t; }
  x[10] = (uint32_t)(0x4818ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xf0000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[24] + x[10];
  if ((fc && !fz)) goto L_3e8414;
  x[10] = (uint32_t)(0x1389ULL);
L_3e83d8:;
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e846c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e83f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (72))), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e86b8;
L_3e83f8:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  if (fz) goto L_3e846c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[11];
  if (!fz) goto L_3e83d8;
  goto L_3e846c;
L_3e8414:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[13] = (uint64_t)t; }
  x[10] = x[30] << 48;
  x[11] = (uint32_t)((uint32_t)x[20] & 0xffffULL);
  x[10] = (x[10] & ~0xffff00000000ULL) | ((x[11] << 32) & 0xffff00000000ULL);
  x[13] = x[13] & 0xffffULL;
  x[10] = (x[10] & ~0xffff0000ULL) | ((x[13] << 16) & 0xffff0000ULL);
  x[10] = (x[10] & ~0xffffULL) | ((x[7] >> 0) & 0xffffULL);
  x[11] = (uint32_t)(0x1389ULL);
L_3e8434:;
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e846c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e8454;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (64))), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e86b8;
L_3e8454:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  if (fz) goto L_3e846c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[13];
  if (!fz) goto L_3e8434;
L_3e846c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[27] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e8484;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e86c4;
L_3e8484:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27]) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((x[27]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((x[27]) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[23] = (uint64_t)t; }
  if (x[23] == 0) goto L_3e8f44;
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((x[27] + (72))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (32))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[9] >> 8) & 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (40))), &t, 4); }
  if ((fc && !fz)) goto L_3e8f44;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfda0UL)), 8); x[16] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[28] & 0xfULL) << 6);
  x[11] = (uint32_t)((uint32_t)x[28] << 4);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x100ULL);
  x[14] = 0x3e84fcULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e9838UL) + (x[8] << 0))), 1); x[15] = (uint64_t)t; }
  x[14] = x[14] + (x[15] << 2);
  x[13] = (uint32_t)((uint32_t)x[10]);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0x7fc00ULL) | (((uint32_t)x[11] << 10) & 0x7fc00ULL));
  x[8] = (uint32_t)((uint32_t)x[21] >> 3);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((sp + (36))), &t, 4); }
  switch (x[14]) { case 0x3e84fcULL: goto L_3e84fc; case 0x3e857cULL: goto L_3e857c; case 0x3e859cULL: goto L_3e859c; case 0x3e85a0ULL: goto L_3e85a0; case 0x3e85c0ULL: goto L_3e85c0; case 0x3e85c4ULL: goto L_3e85c4; case 0x3e85ccULL: goto L_3e85cc; case 0x3e85d8ULL: goto L_3e85d8; case 0x3e85e8ULL: goto L_3e85e8; case 0x3e85f0ULL: goto L_3e85f0; case 0x3e8608ULL: goto L_3e8608; case 0x3e8620ULL: goto L_3e8620; case 0x3e8630ULL: goto L_3e8630; case 0x3e863cULL: goto L_3e863c; case 0x3e864cULL: goto L_3e864c; case 0x3e865cULL: goto L_3e865c; case 0x3e8678ULL: goto L_3e8678; case 0x3e8680ULL: goto L_3e8680; case 0x3e8684ULL: goto L_3e8684; case 0x3e8688ULL: goto L_3e8688; case 0x3e868cULL: goto L_3e868c; case 0x3e8690ULL: goto L_3e8690; case 0x3e8698ULL: goto L_3e8698; case 0x3e86a0ULL: goto L_3e86a0; case 0x3e86acULL: goto L_3e86ac; case 0x3e86b0ULL: goto L_3e86b0; case 0x3e86b4ULL: goto L_3e86b4; case 0x3e86b8ULL: goto L_3e86b8; case 0x3e86bcULL: goto L_3e86bc; case 0x3e86c4ULL: goto L_3e86c4; case 0x3e86c8ULL: goto L_3e86c8; case 0x3e86ccULL: goto L_3e86cc; case 0x3e86d0ULL: goto L_3e86d0; case 0x3e86d4ULL: goto L_3e86d4; case 0x3e86d8ULL: goto L_3e86d8; case 0x3e86dcULL: goto L_3e86dc; case 0x3e86e0ULL: goto L_3e86e0; case 0x3e86e8ULL: goto L_3e86e8; case 0x3e8714ULL: goto L_3e8714; case 0x3e8720ULL: goto L_3e8720; case 0x3e88f8ULL: goto L_3e88f8; default: abort(); }  // jump table
L_3e84fc:;
  if ((uint32_t)x[12] == 0) goto L_3e89a4;
  x[10] = (uint32_t)((uint32_t)x[22]);
  x[11] = x[8] << 3;
  if (x[26] == 0) goto L_3e8b78;
  if ((uint32_t)x[22] == 0) goto L_3e8b70;
  x[17] = 0xf000000000000ULL;
  x[0] = 0xf0000000000ULL;
  v[1] = ((u128)x[17] << 64) | (u128)x[17];
  x[17] = 0xf00000000ULL;
  v[2] = ((u128)x[0] << 64) | (u128)x[0];
  x[0] = (uint32_t)(0xf000000ULL);
  v[3] = ((u128)x[17] << 64) | (u128)x[17];
  x[17] = (uint32_t)(0xf0000ULL);
  x[16] = 0xfULL;
  v[4] = ((u128)x[0] << 64) | (u128)x[0];
  x[0] = (uint32_t)(0xf00ULL);
  v[5] = ((u128)x[17] << 64) | (u128)x[17];
  x[17] = (uint32_t)(0xfULL);
  x[9] = 0ULL;
  x[12] = (uint32_t)((uint32_t)x[21] & 0xfffffff8ULL);
  x[13] = (uint32_t)((uint32_t)x[8] << 2);
  x[14] = x[8] & 0x1ffffffeULL;
  x[15] = x[8] << 2;
  x[16] = (x[16] & ~0xffff000000000000ULL) | 0xf000000000000ULL;
  v[0] = ((u128)0xff00000000000000ULL << 64) | (u128)0xff00000000000000ULL;
  v[6] = ((u128)x[0] << 64) | (u128)x[0];
  v[7] = ((u128)x[17] << 64) | (u128)x[17];
  x[17] = x[23];
  x[0] = x[26];
  if ((uint32_t)x[8] != 0) goto L_3e858c;
L_3e8574:;
  x[9] = x[9] + (1);
  x[0] = x[0] + x[15];
L_3e857c:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[17] + x[11];
  if (fz) goto L_3e8b70;
  if ((uint32_t)x[8] == 0) goto L_3e8574;
L_3e858c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e85dc;
  x[5] = x[9] * x[13];
  x[4] = x[9] * x[12];
L_3e859c:;
  x[1] = x[5] + x[13];
L_3e85a0:;
  x[1] = x[26] + x[1];
  x[2] = x[23] + x[4];
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[14];
  x[2] = x[17];
  x[3] = x[0];
  if (fc) goto L_3e863c;
  x[2] = x[4] + x[12];
L_3e85c0:;
  x[1] = x[26] + x[5];
L_3e85c4:;
  x[2] = x[23] + x[2];
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_3e85cc:;
  x[1] = x[14];
  x[2] = x[17];
  x[3] = x[0];
L_3e85d8:;
  if (fc) goto L_3e863c;
L_3e85dc:;
  x[1] = 0ULL;
L_3e85e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 2))), 4); x[2] = (uint64_t)t; }
  x[6] = x[2] | (x[2] << 24);
L_3e85e8:;
  x[5] = x[2] >> 28;
  x[6] = x[6] & x[16];
L_3e85f0:;
  x[4] = x[2] >> 20;
  x[6] = (x[6] & ~0xf00000000000000ULL) | ((x[5] << 56) & 0xf00000000000000ULL);
  x[3] = x[2] >> 16;
  x[7] = (uint32_t)((uint32_t)x[2] << 12);
  x[6] = (x[6] & ~0xf0000000000ULL) | ((x[4] << 40) & 0xf0000000000ULL);
  x[20] = (uint32_t)((uint32_t)x[2] << 8);
L_3e8608:;
  x[7] = x[7] & 0xf000000ULL;
  x[6] = (x[6] & ~0xf00000000ULL) | ((x[3] << 32) & 0xf00000000ULL);
  x[2] = (uint32_t)((uint32_t)x[2] << 4);
  x[20] = x[20] & 0xf0000ULL;
  x[3] = x[6] | x[7];
  x[2] = x[2] & 0xf00ULL;
L_3e8620:;
  x[3] = x[3] | x[20];
  x[2] = x[3] | x[2];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[17] + (x[1] << 3))), &t, 8); }
  x[1] = x[1] + (1);
L_3e8630:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e85e0;
  goto L_3e8574;
L_3e863c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); v[16] = (u128)t; }
  x[3] = x[3] + (8);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffffffffffULL)) << (64 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 24) & 0xffffffffffffffffULL)) << (64 * i); } v[19] = r; }
L_3e864c:;
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 28) & 0xffffffffffffffffULL)) << (64 * i); } v[18] = r; }
  v[19] = (v[19] & v[1]);
  v[17] = (v[17] & v[7]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 20) & 0xffffffffffffffffULL)) << (64 * i); } v[20] = r; }
L_3e865c:;
  v[18] = (v[18] & v[0]);
  v[17] = (v[19] | v[17]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 16) & 0xffffffffffffffffULL)) << (64 * i); } v[21] = r; }
  v[20] = (v[20] & v[2]);
  v[17] = (v[17] | v[18]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 12) & 0xffffffffffffffffULL)) << (64 * i); } v[22] = r; }
  v[21] = (v[21] & v[3]);
L_3e8678:;
  v[17] = (v[17] | v[20]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 8) & 0xffffffffffffffffULL)) << (64 * i); } v[23] = r; }
L_3e8680:;
  v[22] = (v[22] & v[4]);
L_3e8684:;
  v[17] = (v[17] | v[21]);
L_3e8688:;
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 4) & 0xffffffffffffffffULL)) << (64 * i); } v[16] = r; }
L_3e868c:;
  v[23] = (v[23] & v[5]);
L_3e8690:;
  v[17] = (v[17] | v[22]);
  v[16] = (v[16] & v[6]);
L_3e8698:;
  v[17] = (v[17] | v[23]);
  v[16] = (v[17] | v[16]);
L_3e86a0:;
  { u128 t = (u128)(v[16]); memcpy((void *)(x[2]), &t, 16); }
  x[2] = x[2] + (16);
  if (!fz) goto L_3e863c;
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_3e86ac:;
  x[1] = x[14];
L_3e86b0:;
  if (!fz) goto L_3e85e0;
L_3e86b4:;
  goto L_3e8574;
L_3e86b8:;
  x[8] = (uint32_t)(0ULL);
L_3e86bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (44))), 4); x[21] = (uint64_t)t; }
  if ((uint32_t)x[21] != 0) goto L_3e9110;
L_3e86c4:;
  x[6] = (uint32_t)(0ULL);
L_3e86c8:;
  goto L_3e8f5c;
L_3e86cc:;
  x[20] = (uint32_t)((uint32_t)x[22]);
L_3e86d0:;
  x[28] = x[8] << 3;
L_3e86d4:;
  if ((uint32_t)x[12] == 0) goto L_3e89c8;
L_3e86d8:;
  if (x[26] == 0) goto L_3e8d30;
L_3e86dc:;
  if ((uint32_t)x[22] == 0) goto L_3e9038;
L_3e86e0:;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (24))), &t, 8); }
  x[24] = 0ULL;
L_3e86e8:;
  x[25] = (uint32_t)((uint32_t)x[21] & 0xfffffff8ULL);
  if ((uint32_t)x[25] != 0) goto L_3e8700;
L_3e86f0:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[20] = (uint64_t)r; }
  x[24] = x[24] + x[28];
  if (fz) goto L_3e909c;
  if ((uint32_t)x[25] == 0) goto L_3e86f0;
L_3e8700:;
  x[0] = x[23] + x[24];
  x[1] = x[26] + x[24];
  x[2] = x[25];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_3e86f0;
L_3e8714:;
  if (x[26] == 0) goto L_3e8b4c;
  x[23] = x[26];
  goto L_3e8e58;
L_3e8720:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[9] = (uint64_t)t; }
  x[11] = x[30] << 48;
  x[13] = (uint32_t)((uint32_t)x[20] & 0xffffULL);
  x[11] = (x[11] & ~0xffff00000000ULL) | ((x[13] << 32) & 0xffff00000000ULL);
  x[14] = x[9] & 0xffffULL;
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 48) << 10);
  x[11] = (x[11] & ~0xffff0000ULL) | ((x[14] << 16) & 0xffff0000ULL);
  x[13] = x[16] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1);
  x[11] = (x[11] & ~0xffffULL) | ((x[7] >> 0) & 0xffffULL);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[30]);
  x[3] = x[13] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[7] << 1);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[27] + (64))), &t, 8); }
  x[11] = (uint32_t)((uint32_t)x[21] >> 2);
  if ((uint32_t)x[12] == 0) goto L_3e8a74;
  if ((uint32_t)x[22] == 0) goto L_3e8b70;
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  x[12] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[7];
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (56))) + 4), &t, 4); }
  x[9] = x[23] + (4);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  x[13] = ((fc && !fz)) ? (uint64_t)x[20] : (uint64_t)(0ULL + 1);
  x[9] = x[10] + x[12];
  x[14] = (uint32_t)(0ULL);
  v[0] = ((u128)0xff000000ff000000ULL << 64) | (u128)0xff000000ff000000ULL;
  v[1] = ((u128)0xf0000000f0000ULL << 64) | 0xf0000000f0000ULL;
  v[2] = ((u128)0xf0000000f00ULL << 64) | 0xf0000000f00ULL;
  x[0] = x[13] + (-1);
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[9] = x[9] + (1);
  v[3] = ((u128)0xf0000000fULL << 64) | 0xf0000000fULL;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (92))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (64))), &t, 8); }
  if ((uint32_t)x[11] != 0) goto L_3e87d4;
L_3e87ac:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 4), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (60))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (92))), &t, 4); }
  if (fc) goto L_3e8b6c;
  if ((uint32_t)x[11] == 0) goto L_3e87ac;
L_3e87d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 4), 4); x[9] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[6] = (uint32_t)(0xffffffffffffffffULL);
  goto L_3e880c;
L_3e87f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[30] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[2] + (1));
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[6] - (uint32_t)x[20]);
  if (fc) goto L_3e87ac;
L_3e880c:;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[11]));
  x[7] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[20]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[6]);
  x[13] = (uint32_t)((uint32_t)x[7] + (1));
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (!fc) ? (uint64_t)x[0] : (uint64_t)(x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[7] + 1));
  x[13] = (uint32_t)(~(uint32_t)x[7]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (!fc) ? (uint64_t)x[0] : (uint64_t)(x[10]);
  if ((uint32_t)x[30] == 0) goto L_3e87f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  x[12] = x[12] + (1);
  x[28] = x[10] + (1);
  x[25] = 0ULL;
  x[26] = x[9] + x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  x[24] = x[28] & 0x1fffffffcULL;
  x[30] = x[9] + (x[10] << 2);
  x[10] = (x[12] >> 2) & 0x7fffffffULL;
  x[16] = x[10] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[10] = (uint64_t)t; }
  goto L_3e888c;
L_3e8878:;
  x[25] = x[25] + (1);
  x[10] = x[10] + (2048);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[21]);
  if (fc) goto L_3e87f0;
L_3e888c:;
  x[13] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3e87f0;
  if ((uint32_t)x[20] == 0) goto L_3e8878;
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[21]);
  x[13] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[13] >> 2));
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[23] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 2);
  if ((!fc || fz)) goto L_3e88f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfda0UL)), 8); x[17] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[25] * (uint32_t)x[21]);
  x[13] = x[25] << 10;
  x[15] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[15] >> 2));
  x[27] = x[26] + x[13];
  x[15] = x[15] << 2;
  x[9] = x[23] + x[15];
  x[27] = x[17] + (x[27] << 1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[27]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3e893c;
  x[9] = x[30] + x[15];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[15] = (uint64_t)t; }
  x[13] = x[15] + x[13];
  x[13] = x[17] + (x[13] << 1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3e893c;
L_3e88f4:;
  x[13] = 0ULL;
L_3e88f8:;
  x[15] = (uint32_t)(0ULL);
L_3e88fc:;
  x[27] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[15]);
L_3e8900:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[13] << 1))), 2); x[9] = (uint64_t)t; }
  x[13] = x[13] + (1);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[9] >> 4);
  x[17] = (uint32_t)((uint32_t)x[9] >> 12);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[9] << 8));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xf000fULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xf000000ULL) | (((uint32_t)x[17] << 24) & 0xf000000ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xf00ULL) | (((uint32_t)x[15] << 8) & 0xf00ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[1]), &t, 4); }
  x[1] = x[1] + (4);
  if (fc) goto L_3e8878;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  if (!fc) goto L_3e8900;
  goto L_3e8878;
L_3e893c:;
  x[9] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[12] >> 2));
  x[13] = 0ULL;
  x[27] = x[23] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2);
  x[1] = x[1] + (x[24] << 2);
  x[15] = x[16];
L_3e8950:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[13] << 0))), 8); v[4] = (u128)t; }
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  x[13] = x[13] + (8);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 8) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 12) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  v[7] = (v[7] & v[1]);
  v[5] = (v[5] & v[3]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 4) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[6] = (v[6] & v[0]);
  v[5] = (v[7] | v[5]);
  v[4] = (v[4] & v[2]);
  v[5] = (v[5] | v[6]);
  v[4] = (v[5] | v[4]);
  { u128 t = (u128)(v[4]); memcpy((void *)(x[27]), &t, 16); }
  x[27] = x[27] + (16);
  if (!fz) goto L_3e8950;
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = x[24];
  x[15] = (uint32_t)((uint32_t)x[24]);
  if (fz) goto L_3e8878;
  goto L_3e88fc;
L_3e89a4:;
  x[5] = x[19] + (52);
  if (x[26] == 0) goto L_3e8d7c;
  x[0] = x[23];
  x[1] = x[26];
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3e6674UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z29xplibgpu_ImageConvBpp4toBpp32PjPKvjjjPKj
  goto L_3e8e58;
L_3e89c8:;
  if (x[26] == 0) goto L_3e8da0;
  if ((uint32_t)x[22] == 0) goto L_3e8e58;
  x[9] = 0ULL;
  x[10] = x[23];
  if ((uint32_t)x[8] != 0) goto L_3e89f0;
L_3e89dc:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = x[26] + x[28];
  if (fz) goto L_3e8e58;
  if ((uint32_t)x[8] == 0) goto L_3e89dc;
L_3e89f0:;
  x[11] = 0ULL;
L_3e89f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[11] << 0))), 8); x[12] = (uint64_t)t; }
  x[13] = x[19] + (52);
  x[11] = x[11] + (8);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[12] & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 2))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(x[10]), &t, 4); }
  x[14] = (x[12] >> 8) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 2))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[10] + (4))), &t, 4); }
  x[14] = (x[12] >> 16) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 2))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[10] + (8))), &t, 4); }
  x[14] = (x[12] >> 24) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 2))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[10] + (12))), &t, 4); }
  x[14] = (x[12] >> 32) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 2))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[10] + (16))), &t, 4); }
  x[14] = (x[12] >> 40) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 2))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[10] + (20))), &t, 4); }
  x[14] = (x[12] >> 48) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 2))), 4); x[14] = (uint64_t)t; }
  x[12] = x[12] >> 54;
  x[12] = x[12] & 0x3fcULL;
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[10] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[12] << 0))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (28))), &t, 4); }
  x[10] = x[10] + (32);
  if (!fz) goto L_3e89f4;
  goto L_3e89dc;
L_3e8a74:;
  if ((uint32_t)x[22] == 0) goto L_3e8e58;
  x[9] = (uint32_t)(0ULL);
  if ((uint32_t)x[11] != 0) goto L_3e8a90;
L_3e8a80:;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3e8e58;
  if ((uint32_t)x[11] == 0) goto L_3e8a80;
L_3e8a90:;
  x[10] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[30] != 0) goto L_3e8ab0;
L_3e8a9c:;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = x[12] + x[20];
  if (fc) goto L_3e8a80;
  if ((uint32_t)x[30] == 0) goto L_3e8a9c;
L_3e8ab0:;
  x[13] = 0ULL;
  x[14] = (uint32_t)((uint32_t)x[10] << 2);
  x[15] = x[3];
  goto L_3e8ad0;
L_3e8ac0:;
  x[13] = x[13] + (1);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[15] + (2048);
  if (fc) goto L_3e8a9c;
L_3e8ad0:;
  x[16] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3e8a9c;
  if ((uint32_t)x[20] == 0) goto L_3e8ac0;
  x[16] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[16] * (uint32_t)x[21]);
  x[17] = 0ULL;
  x[16] = x[23] + ((uint64_t)(uint32_t)(uint32_t)x[16] << 2);
L_3e8aec:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[17] << 1))), 2); x[0] = (uint64_t)t; }
  x[1] = x[19] + (52);
  x[2] = x[0] & 0xfULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (x[2] << 2))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(x[16]), &t, 4); }
  x[2] = (x[0] >> 4) & 0xfULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (x[2] << 2))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (4))), &t, 4); }
  x[2] = (x[0] >> 8) & 0xfULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (x[2] << 2))), 4); x[2] = (uint64_t)t; }
  x[0] = x[0] >> 10;
  x[0] = x[0] & 0x3cULL;
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (x[0] << 0))), 4); x[1] = (uint64_t)t; }
  x[0] = x[17] + (1);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[16] + (12))), &t, 4); }
  if (fc) goto L_3e8ac0;
  x[17] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[17]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = x[16] + (16);
  x[17] = x[0];
  if (!fc) goto L_3e8aec;
  goto L_3e8ac0;
L_3e8b4c:;
  x[8] = (uint32_t)(0x1000100ULL);
  x[0] = x[29] + (-96);
  x[1] = x[23];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (-94))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-92))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6bf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam22storeImageBpp16ToBpp32EPK8PS1_RECTPj
  goto L_3e8e58;
L_3e8b6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[24] = (uint64_t)t; }
L_3e8b70:;
  x[26] = (uint32_t)(0ULL);
  goto L_3e8e5c;
L_3e8b78:;
  if ((uint32_t)x[22] == 0) goto L_3e8b70;
  x[1] = 0xf000000000000ULL;
  v[1] = ((u128)x[1] << 64) | (u128)x[1];
  x[1] = 0xf0000000000ULL;
  v[2] = ((u128)x[1] << 64) | (u128)x[1];
  x[1] = 0xf00000000ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfda0UL)), 8); x[14] = (uint64_t)t; }
  v[3] = ((u128)x[1] << 64) | (u128)x[1];
  x[1] = (uint32_t)(0xf000000ULL);
  v[4] = ((u128)x[1] << 64) | (u128)x[1];
  x[1] = (uint32_t)(0xf0000ULL);
  v[5] = ((u128)x[1] << 64) | (u128)x[1];
  x[1] = (uint32_t)(0xf00ULL);
  x[0] = 0xfULL;
  v[6] = ((u128)x[1] << 64) | (u128)x[1];
  x[1] = (uint32_t)(0xfULL);
  x[9] = x[24];
  x[12] = 0ULL;
  x[14] = x[14] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
  x[15] = (uint32_t)((uint32_t)x[21] & 0xfffffff8ULL);
  x[16] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[8] << 1));
  x[17] = x[8] & 0x1ffffffeULL;
  x[0] = (x[0] & ~0xffff000000000000ULL) | 0xf000000000000ULL;
  v[0] = ((u128)0xff00000000000000ULL << 64) | (u128)0xff00000000000000ULL;
  v[7] = ((u128)x[1] << 64) | (u128)x[1];
  x[1] = x[23];
  if ((uint32_t)x[8] != 0) goto L_3e8c00;
L_3e8be8:;
  x[12] = x[12] + (1);
  x[14] = x[14] + (2048);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[1] + x[11];
  if (fz) goto L_3e908c;
  if ((uint32_t)x[8] == 0) goto L_3e8be8;
L_3e8c00:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e8c44;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfda0UL)), 8); x[6] = (uint64_t)t; }
  x[3] = x[12] << 10;
  x[2] = x[12] * x[15];
  x[4] = x[3] + x[16];
  x[4] = x[6] + (x[4] << 1);
  x[5] = x[23] + x[2];
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3e8ca4;
  x[3] = x[3] + x[13];
  x[2] = x[2] + x[15];
  x[3] = x[6] + (x[3] << 1);
  x[2] = x[23] + x[2];
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3e8ca4;
L_3e8c44:;
  x[2] = 0ULL;
L_3e8c48:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[2] << 2))), 4); x[3] = (uint64_t)t; }
  x[7] = x[3] | (x[3] << 24);
  x[6] = x[3] >> 28;
  x[7] = x[7] & x[0];
  x[5] = x[3] >> 20;
  x[7] = (x[7] & ~0xf00000000000000ULL) | ((x[6] << 56) & 0xf00000000000000ULL);
  x[4] = x[3] >> 16;
  x[20] = (uint32_t)((uint32_t)x[3] << 12);
  x[7] = (x[7] & ~0xf0000000000ULL) | ((x[5] << 40) & 0xf0000000000ULL);
  x[24] = (uint32_t)((uint32_t)x[3] << 8);
  x[20] = x[20] & 0xf000000ULL;
  x[7] = (x[7] & ~0xf00000000ULL) | ((x[4] << 32) & 0xf00000000ULL);
  x[3] = (uint32_t)((uint32_t)x[3] << 4);
  x[24] = x[24] & 0xf0000ULL;
  x[4] = x[7] | x[20];
  x[3] = x[3] & 0xf00ULL;
  x[4] = x[4] | x[24];
  x[3] = x[4] | x[3];
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[1] + (x[2] << 3))), &t, 8); }
  x[2] = x[2] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e8c48;
  goto L_3e8be8;
L_3e8ca4:;
  x[2] = 0ULL;
  x[3] = x[17];
  x[4] = x[1];
L_3e8cb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[2] << 0))), 8); v[16] = (u128)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[3] = (uint64_t)r; }
  x[2] = x[2] + (8);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffffffffffULL)) << (64 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 24) & 0xffffffffffffffffULL)) << (64 * i); } v[19] = r; }
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 28) & 0xffffffffffffffffULL)) << (64 * i); } v[18] = r; }
  v[19] = (v[19] & v[1]);
  v[17] = (v[17] & v[7]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 20) & 0xffffffffffffffffULL)) << (64 * i); } v[20] = r; }
  v[18] = (v[18] & v[0]);
  v[17] = (v[19] | v[17]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 16) & 0xffffffffffffffffULL)) << (64 * i); } v[21] = r; }
  v[20] = (v[20] & v[2]);
  v[17] = (v[17] | v[18]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 12) & 0xffffffffffffffffULL)) << (64 * i); } v[22] = r; }
  v[21] = (v[21] & v[3]);
  v[17] = (v[17] | v[20]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 8) & 0xffffffffffffffffULL)) << (64 * i); } v[23] = r; }
  v[22] = (v[22] & v[4]);
  v[17] = (v[17] | v[21]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 4) & 0xffffffffffffffffULL)) << (64 * i); } v[16] = r; }
  v[23] = (v[23] & v[5]);
  v[17] = (v[17] | v[22]);
  v[16] = (v[16] & v[6]);
  v[17] = (v[17] | v[23]);
  v[16] = (v[17] | v[16]);
  { u128 t = (u128)(v[16]); memcpy((void *)(x[4]), &t, 16); }
  x[4] = x[4] + (16);
  if (!fz) goto L_3e8cb0;
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[17];
  if (!fz) goto L_3e8c48;
  goto L_3e8be8;
L_3e8d30:;
  if ((uint32_t)x[22] == 0) goto L_3e9038;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfda0UL)), 8); x[8] = (uint64_t)t; }
  x[24] = x[27];
  x[25] = (uint32_t)((uint32_t)x[21] & 0xfffffff8ULL);
  x[26] = x[23];
  x[27] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
  if ((uint32_t)x[25] != 0) goto L_3e8d68;
L_3e8d54:;
  x[27] = x[27] + (2048);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[20] = (uint64_t)r; }
  x[26] = x[26] + x[28];
  if (fz) goto L_3e9098;
  if ((uint32_t)x[25] == 0) goto L_3e8d54;
L_3e8d68:;
  x[0] = x[26];
  x[1] = x[27];
  x[2] = x[25];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_3e8d54;
L_3e8d7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfda0UL)), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1000ULL);
  x[0] = x[23];
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[1] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
  x[3] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3e6674UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z29xplibgpu_ImageConvBpp4toBpp32PjPKvjjjPKj
  goto L_3e8e58;
L_3e8da0:;
  if ((uint32_t)x[22] == 0) goto L_3e8e58;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfda0UL)), 8); x[9] = (uint64_t)t; }
  x[10] = 0ULL;
  x[11] = x[23];
  x[26] = (uint32_t)(0x2ULL);
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
  if ((uint32_t)x[8] != 0) goto L_3e8dd4;
L_3e8dc0:;
  x[10] = x[10] + (1);
  x[9] = x[9] + (2048);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e8e5c;
  if ((uint32_t)x[8] == 0) goto L_3e8dc0;
L_3e8dd4:;
  x[12] = 0ULL;
L_3e8dd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[12] << 0))), 8); x[13] = (uint64_t)t; }
  x[14] = x[19] + (52);
  x[12] = x[12] + (8);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[13] & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[15] << 2))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(x[11]), &t, 4); }
  x[15] = (x[13] >> 8) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[15] << 2))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[11] + (4))), &t, 4); }
  x[15] = (x[13] >> 16) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[15] << 2))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[11] + (8))), &t, 4); }
  x[15] = (x[13] >> 24) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[15] << 2))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[11] + (12))), &t, 4); }
  x[15] = (x[13] >> 32) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[15] << 2))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[11] + (16))), &t, 4); }
  x[15] = (x[13] >> 40) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[15] << 2))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[11] + (20))), &t, 4); }
  x[15] = (x[13] >> 48) & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[15] << 2))), 4); x[15] = (uint64_t)t; }
  x[13] = x[13] >> 54;
  x[13] = x[13] & 0x3fcULL;
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[11] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 0))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (28))), &t, 4); }
  x[11] = x[11] + (32);
  if (!fz) goto L_3e8dd8;
  goto L_3e8dc0;
L_3e8e58:;
  x[26] = (uint32_t)(0x2ULL);
L_3e8e5c:;
  x[0] = (uint32_t)(0xcf5ULL);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bca20UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glPixelStorei
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[25] = x[27];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25] + (44)), 4); x[8] = (uint64_t)t; }
  x[25] = x[25] + (44);
  if ((uint32_t)x[8] == 0) goto L_3e8f0c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (48))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e8ef8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (52))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e8ef8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (56))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e8ef8;
  x[0] = (uint32_t)(0x84c0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bdaa0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glActiveTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xde1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ca420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3e9040;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e90a8;
  x[0] = (uint32_t)(0xde1ULL);
  x[6] = (uint32_t)(0x1909ULL);
  x[7] = (uint32_t)(0x1401ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d2820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexSubImage2D
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  goto L_3e90dc;
L_3e8ef8:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cc500UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glDeleteTextures
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[25]), &t, 4); }
L_3e8f0c:;
  x[0] = (uint32_t)(0x84c0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[27] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[27] + (48))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[27] + (56))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bdaa0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glActiveTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x1ULL);
  x[1] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cd090UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGenTextures
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (44))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e8f3c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  if ((uint32_t)x[0] == 0) goto L_3e8f90;
L_3e8f3c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[25]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[17] = (uint64_t)t; }
L_3e8f44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[8] = (uint64_t)t; }
  x[6] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[27]), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((x[0] + (8))), &t, 8); }
L_3e8f5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e92f8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[27] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[6]);
  sp = sp + (224);
  return lift_x01{x[0], x[1]};
L_3e8f90:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xde1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ca420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3e8fe0;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e900c;
  x[0] = (uint32_t)(0xde1ULL);
  x[2] = (uint32_t)(0x1909ULL);
  x[6] = (uint32_t)(0x1909ULL);
  x[7] = (uint32_t)(0x1401ULL);
  x[1] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b9fc0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexImage2D
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  goto L_3e90dc;
L_3e8fe0:;
  x[0] = (uint32_t)(0xde1ULL);
  x[2] = (uint32_t)(0x1908ULL);
  x[6] = (uint32_t)(0x1908ULL);
  x[7] = (uint32_t)(0x1401ULL);
  x[1] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b9fc0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexImage2D
  goto L_3e9068;
L_3e900c:;
  x[0] = (uint32_t)(0xde1ULL);
  x[2] = (uint32_t)(0x1906ULL);
  x[6] = (uint32_t)(0x1906ULL);
  x[7] = (uint32_t)(0x1401ULL);
  x[1] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b9fc0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexImage2D
  goto L_3e90d0;
L_3e9038:;
  x[26] = (uint32_t)(0x1ULL);
  goto L_3e8e5c;
L_3e9040:;
  x[0] = (uint32_t)(0xde1ULL);
  x[6] = (uint32_t)(0x1908ULL);
  x[7] = (uint32_t)(0x1401ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d2820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexSubImage2D
L_3e9068:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  x[9] = x[27] + (16);
  x[10] = x[19] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[27] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[27] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (24))), &t, 8); }
  goto L_3e90dc;
L_3e908c:;
  x[26] = (uint32_t)(0ULL);
  x[24] = x[9];
  goto L_3e8e5c;
L_3e9098:;
  x[27] = x[24];
L_3e909c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[24] = (uint64_t)t; }
  x[26] = (uint32_t)(0x1ULL);
  goto L_3e8e5c;
L_3e90a8:;
  x[0] = (uint32_t)(0xde1ULL);
  x[6] = (uint32_t)(0x1906ULL);
  x[7] = (uint32_t)(0x1401ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2d2820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexSubImage2D
L_3e90d0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e9fe4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e9fe4
L_3e90dc:;
  x[8] = (uint32_t)(0x4818ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  x[8] = x[24] + x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[6] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[27] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[27]), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((x[8] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[17] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (44))), 4); x[21] = (uint64_t)t; }
  if ((uint32_t)x[21] == 0) goto L_3e86c4;
L_3e9110:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (56))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x3ULL);
  x[11] = (uint32_t)(0x20ULL);
  x[20] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x1cULL);
  x[9] = (!fc) ? (uint64_t)x[9] : (uint64_t)(x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (x[9] << 0))), 4); x[22] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3e9194;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (156))), 4); x[8] = (uint64_t)t; }
  x[23] = x[17];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e916c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (152))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e916c;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3e926c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (160))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e926c;
L_3e916c:;
  x[24] = x[0];
  x[0] = (uint32_t)(0x84c0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bdaa0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glActiveTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xde1ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ca420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = x[24];
  x[17] = x[23];
L_3e9194:;
  x[23] = x[17];
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3e9214;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[8] = (uint64_t)t; }
  x[24] = x[0];
  if ((uint32_t)x[8] != 0) goto L_3e91b4;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e9fe4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e9fe4
L_3e91b4:;
  x[0] = (uint32_t)(0x84c1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bdaa0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glActiveTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xde1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ca420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x84c0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bdaa0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glActiveTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xde1ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ca420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBindTexture
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cbb30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glUseProgram
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (52))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cf200UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glUniform1i
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[8] = x[24] + (56);
  x[1] = (uint32_t)(0x1ULL);
  goto L_3e922c;
L_3e9214:;
  x[24] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cbb30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glUseProgram
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[1] = (uint32_t)(0ULL);
  x[8] = x[24] + (60);
L_3e922c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cf200UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glUniform1i
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (36))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7520UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnableVertexAttribArray
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7520UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnableVertexAttribArray
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (44))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7520UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnableVertexAttribArray
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[24] + (152))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[24] + (152))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  x[0] = x[24];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[24] + (160))), &t, 8); }
L_3e926c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (180))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  x[0] = (uint32_t)(0xde1ULL);
  x[1] = (uint32_t)(0x2801ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x2600ULL);
  x[20] = (uint32_t)(((fc && !fz)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cca10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexParameteri
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xde1ULL);
  x[1] = (uint32_t)(0x2800ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cca10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexParameteri
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (181))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2901ULL);
  x[0] = (uint32_t)(0xde1ULL);
  x[1] = (uint32_t)(0x2802ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x812fULL);
  x[20] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cca10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexParameteri
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0xde1ULL);
  x[1] = (uint32_t)(0x2803ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2cca10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glTexParameteri
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 1); x[8] = (uint64_t)t; }
  x[17] = x[23];
  x[6] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  goto L_3e8f5c;
L_3e92f8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3e8018(0x3e8018UL, (void *)&asm_3e8018);
