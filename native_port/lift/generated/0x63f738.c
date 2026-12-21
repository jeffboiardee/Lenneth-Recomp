#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_ @ 0x53f738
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

static lift_x01 asm_53f738(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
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
  x[16] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  if (x[1] == 0) goto L_53fb98;
  if (x[2] == 0) goto L_53fb98;
  if (x[3] == 0) goto L_53fb98;
  x[21] = x[4];
  if (x[4] == 0) goto L_53fb98;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1f39ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)(0x12ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xfffffff8ULL) | (((uint32_t)x[0] << 3) & 0xfffffff8ULL));
  x[19] = x[1];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[11] = 0xfffffffffffffd00ULL;
  x[27] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  x[17] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[13]));
  x[9] = (uint32_t)(0x1c03ULL);
  goto L_53f7c8;
L_53f7bc:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0xcULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[9] = x[9] + (12);
  if (fz) goto L_53f840;
L_53f7c8:;
  x[12] = x[8] + x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (7928))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f7bc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (7932))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f7bc;
  x[12] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (-1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f7bc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f7bc;
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-3))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[2]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-2))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[3]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (-5))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[17]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  goto L_53fb98;
L_53f840:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 1); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (7148))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x4ULL);
  x[12] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[1]) ? ((uint32_t)x[13] / (uint32_t)x[1]) : 0);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x3eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53f88c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7152))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7150))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (7148))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (7152))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (7150))), &t, 2); }
  goto L_53f890;
L_53f88c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7150))), 2); x[13] = (uint64_t)t; }
L_53f890:;
  x[13] = (uint32_t)((uint32_t)x[12] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[13] << 0));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xddULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53f8e0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7154))), 2); x[14] = (uint64_t)t; }
  x[13] = 0xfffffffffffffd0cULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (7148))), &t, 4); }
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  x[14] = (uint32_t)((uint32_t)x[14] & (uint32_t)x[10]);
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (7154))), &t, 2); }
L_53f8b8:;
  x[8] = x[8] + x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7922))), 2); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[14] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f8cc;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (7916))), &t, 4); }
L_53f8cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  if (x[13] == 0) goto L_53f8e0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7154))), 2); x[14] = (uint64_t)t; }
  x[13] = x[13] + (12);
  goto L_53f8b8;
L_53f8e0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (7152))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53f8f0;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (7152))), &t, 2); }
L_53f8f0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7148))), 2); x[26] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1f39ULL);
  x[11] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (7148))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7154))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[10] << 6));
  if ((uint32_t)x[11] == 0) goto L_53f924;
  x[10] = (uint32_t)((uint32_t)x[10] + (640));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7150))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (256));
  goto L_53f930;
L_53f924:;
  x[10] = (uint32_t)((uint32_t)x[10] + (512));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7150))), 2); x[10] = (uint64_t)t; }
L_53f930:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (42))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] >> ((uint32_t)x[9] & 31));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (46))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  if ((!fz && fn == fv)) goto L_53f974;
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  x[8] = x[8] + (1416);
  goto L_53f99c;
L_53f974:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53f990;
  x[9] = (uint32_t)((uint32_t)x[0] + (8));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfULL);
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3);
  x[8] = x[8] + (1624);
  goto L_53f99c;
L_53f990:;
  x[9] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3);
  x[8] = x[8] + (1488);
L_53f99c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[0] = sp + (40);
  x[20] = x[8] + (x[9] << 2);
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (-124))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + x[9];
  x[1] = x[8] + x[10];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (46))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53fac4;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc527c4UL)), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_53fac4;
  x[24] = 0ULL;
  x[20] = x[20] + (-128);
  x[28] = (uint64_t)&LIFT_DATA_AT(0x914730UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52828UL);
  goto L_53fa04;
L_53f9f4:;
  x[24] = x[24] + (1);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = x[28] + (12);
  if (fz) goto L_53fac4;
L_53fa04:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f9f4;
  { int32_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[22] + (x[8] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[23] = (uint64_t)t; }
  if (x[23] == 0) goto L_53fa9c;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (46))), 2); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52784UL) + (x[8] << 3))), &t, 8); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52784UL);
  if ((uint32_t)x[9] == 0) goto L_53fa9c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if (fc) goto L_53fa60;
  x[8] = (uint32_t)(0x20ULL);
  goto L_53fa6c;
L_53fa60:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53fa9c;
  x[8] = (uint32_t)(0x40ULL);
L_53fa6c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 2); }
  x[8] = (uint32_t)(0x1e1ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x100000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (50))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  x[0] = sp + (48);
  x[1] = x[23];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (54))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  x[1] = x[23] + (32);
  x[0] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
L_53fa9c:;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53f9f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc527c4UL)), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_53f9f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (52))), 4); x[0] = (uint64_t)t; }
  x[1] = 0ULL;
  x[2] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5403c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z24vpPspBattleIconLoadImageiP8PS1_RECTi
  goto L_53f9f4;
L_53fac4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7154))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (7156))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (x[9] << 1);
  x[9] = x[9] << 2;
  x[8] = x[8] + x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[8] + (7160))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[10] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (7164))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[10] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (7166))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7150))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1c00ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1c01ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1c02ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1c03ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (7156))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[9] = (uint32_t)((uint32_t)x[9] & 0x3fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (7156))), &t, 2); }
L_53fb98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53fbc8;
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
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_53fbc8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_53f738(0x53f738UL, (void *)&asm_53f738);
