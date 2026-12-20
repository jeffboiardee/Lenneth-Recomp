#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field17AfterImageProcessEP10ACTIONDATA @ 0x495054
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

static lift_x01 asm_495054(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-256);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  x[29] = sp + (240);
  x[11] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[0] + (20))), 4); x[14] = (uint64_t)(int64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_49511c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 2); x[8] = (uint64_t)t; }
  x[12] = x[0] + (40);
L_4950a4:;
  x[9] = (uint32_t)(0x118ULL);
  x[9] = x[13] + x[14] * x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (192))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_495124;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x118ULL);
  x[20] = x[13] + x[14] * x[9];
  x[15] = x[0] + (40);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (32))), &t, 8); }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_49512c;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[15]), &t, 4); }
  if ((uint32_t)x[14] != 0) goto L_495114;
  x[10] = (uint32_t)(0x118ULL);
  x[10] = x[13] + x[14] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (244))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 3) & 1) == 0) goto L_49510c;
  if ((uint32_t)x[9] == 0) goto L_49510c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) == 0) goto L_495114;
L_49510c:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (6))), &t, 1); }
L_495114:;
  x[27] = (uint32_t)(0x80ULL);
  goto L_495190;
L_49511c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4954d4;
L_495124:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[0]), &t, 8); }
  goto L_495558;
L_49512c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (24))), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2aULL);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x15ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[8] + (21));
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (56))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[8] + (21));
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[8] + (21));
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (88))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[8] + (21));
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[8] + (21));
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_495190:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x118ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[14] = x[13] + x[14] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14] + (208)), 8); x[21] = (uint64_t)t; }
  x[14] = x[14] + (208);
  x[10] = (uint32_t)(0x48ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((sp + (40))), &t, 8); }
  x[8] = x[8] + x[9] * x[10];
  x[11] = x[14] + (-56);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (88))), &t, 8); }
  x[11] = x[14] + (-52);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (80))), &t, 8); }
  x[11] = x[8] + (456);
  x[16] = x[14];
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (-10))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (-11))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[16] + (60)), 1); x[11] = (uint64_t)t; }
  x[16] = x[16] + (60);
  x[13] = x[15] + (8);
  x[15] = x[14];
  x[22] = x[8] + (432);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15] + (36)), 4); x[11] = (uint64_t)t; }
  x[15] = x[15] + (36);
  x[8] = x[8] + (460);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 4));
  x[25] = 0ULL;
  x[12] = (uint32_t)(0x3ULL);
  x[23] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (52))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] | 0x4000ULL);
  x[19] = x[14] + (46);
  x[11] = (uint32_t)(0x3b800000ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[15]), &t, 4); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[16]), &t, 1); }
  goto L_49525c;
L_495244:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[13] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[27] + (-10));
  x[11] = (uint32_t)(0x3b800000ULL);
L_495250:;
  x[25] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_49541c;
L_49525c:;
  x[8] = x[25] << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[8] << 0))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_49541c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4953cc;
  x[9] = x[13] + (x[25] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
L_495288:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[26] = (uint64_t)t; }
  if ((uint32_t)x[26] == 0) goto L_495244;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[9] = (uint64_t)t; }
  x[24] = x[8] + (16);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[25] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); v[3] = (u128)t; }
  x[28] = x[9] + (12);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[9] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  goto L_4952f8;
L_4952d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (13))), 1); x[8] = (uint64_t)t; }
  x[9] = x[24] + (16);
  x[26] = (uint32_t)((uint32_t)x[26] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x40ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[8] + (14);
  if ((fz || fn != fv)) goto L_495244;
L_4952f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (13))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[8] >> 4) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[11] ^ (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[9] | 0x4ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  if ((uint32_t)x[4] != 0) goto L_495374;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_495374;
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_495374;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (5))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_495374;
  x[4] = x[29] + (-108);
  x[0] = x[20];
  x[1] = x[21];
  x[2] = x[24];
  v[0] = v[8];
  v[1] = v[9];
  x[3] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6374UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15SetCharPrimSprtEP8CHARDATAP20MOTIONANIME_HEADDATAP14MOTION_TEXDATAffiRt
  if (x[0] == 0) goto L_4952d8;
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (10))), &t, 1); }
  goto L_4952d8;
L_495374:;
  x[0] = x[20];
  x[1] = x[21];
  x[2] = x[24];
  v[0] = v[8];
  v[1] = v[9];
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5764UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SetCharPrimPolyFT4EP8CHARDATAP20MOTIONANIME_HEADDATAP14MOTION_TEXDATAffiiP11MAPINFODATA
  if (x[0] == 0) goto L_4952d8;
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (36))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (37))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (38))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (56))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (57))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (58))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (76))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (77))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (78))), &t, 1); }
  goto L_4952d8;
L_4953cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  x[9] = x[13] + (x[25] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); v[1] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { double a = lift_f32(v[2]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_495288;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); v[2] = (u128)t; }
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_495250;
  goto L_495288;
L_49541c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_495558;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_49551c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (72))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (56))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (40))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (24))), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[12] + (88))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[12] + (72))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[12] + (56))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[12] + (40))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(x[13]), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[12] + (24))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[12] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x118ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[12] + (18))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[10] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (262))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (20))), &t, 1); }
  goto L_495558;
L_4954d4:;
  x[8] = (uint32_t)(0xb4ULL);
  x[12] = x[0];
  x[9] = (uint32_t)(0x118ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[12] + (40)), &t, 4); }
  x[12] = x[12] + (40);
  x[8] = x[13] + x[14] * x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[12] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[12] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[12] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[12] + (56))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[12] + (72))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[12] + (88))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (4))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (-32))), &t, 1); }
  goto L_4950a4;
L_49551c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[10] = (uint64_t)t; }
  x[8] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (88)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (88);
  if (x[9] != 0) goto L_495550;
  x[8] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (72)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (72);
  if (x[9] != 0) goto L_495550;
  x[8] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (56)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (56);
  if (x[9] != 0) goto L_495550;
  x[8] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (40)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (40);
  if (x[9] == 0) goto L_49558c;
L_495550:;
  x[13] = x[8];
L_495554:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[13]), &t, 8); }
L_495558:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4955b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (256);
  return lift_x01{x[0], x[1]};
L_49558c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10] + (24)), 8); x[8] = (uint64_t)t; }
  x[10] = x[10] + (24);
  if (x[8] == 0) goto L_49559c;
  x[13] = x[10];
  goto L_495554;
L_49559c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_495554;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  goto L_495558;
L_4955b0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_495054(0x495054UL, (void *)&asm_495054);
