#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z22Draw_SplinePartycleFthPv @ 0x4e4b0c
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

static lift_x01 asm_4e4b0c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-304);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  x[29] = sp + (288);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (144))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-130))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-136))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[10] + (1216);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (128))), &t, 8); }
  if ((fn != fv)) goto L_4e535c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (14))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (96))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[24] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[26] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] & 0x8000ULL);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] >> 15));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 49));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (92))), &t, 4); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((sp + (136))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(((sp + (64))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (60))), &t, 4); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (122))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4e4c18;
  goto L_4e4bf0;
L_4e4bec:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (122))), &t, 1); }
L_4e4bf0:;
  x[28] = (uint32_t)((uint32_t)x[8]);
L_4e4bf4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  x[23] = x[23] + (124);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[28]);
  if ((fn == fv)) goto L_4e5360;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (122))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4e4bf0;
L_4e4c18:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (112))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_4e4c30;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (112))), &t, 2); }
  goto L_4e4bf4;
L_4e4c30:;
  x[20] = (uint32_t)((uint32_t)x[24]);
  x[19] = (uint32_t)((uint32_t)x[25]);
  x[27] = (uint32_t)((uint32_t)x[26]);
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_4e4c70;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (123))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[10] = (uint64_t)r; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[23] + (123))), &t, 1); }
  if (fz) goto L_4e4bec;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[24]);
  x[11] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[25]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[26]);
  x[20] = (uint32_t)(((uint32_t)x[12]) ? ((uint32_t)x[8] / (uint32_t)x[12]) : 0);
  x[19] = (uint32_t)(((uint32_t)x[12]) ? ((uint32_t)x[11] / (uint32_t)x[12]) : 0);
  x[27] = (uint32_t)(((uint32_t)x[12]) ? ((uint32_t)x[10] / (uint32_t)x[12]) : 0);
L_4e4c70:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (96))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (114))), 2); x[10] = (uint64_t)(int64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[23] + (64))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[23] + (64))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[23] + (48))), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[23] + (104))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[10] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (88))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[23] + (72))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[23] + (56))), &t, 16); }
  if (!fc) goto L_4e4bf4;
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (84))), &t, 4); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4e4cb4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (32))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (34))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (36))), 2); x[10] = (uint64_t)t; }
  goto L_4e4de8;
L_4e4cb4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (116))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5556ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x55550000ULL);
  x[9] = x[10] * x[9];
  x[11] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[23] + (116))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[12] = (uint64_t)t; }
  x[8] = x[9] >> 63;
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[12] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  if (!fz) goto L_4e4d28;
  x[11] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[10]);
  x[12] = (uint32_t)(0x1000000ULL);
  x[11] = (uint32_t)(((uint32_t)x[11]) ? ((uint32_t)x[12] / (uint32_t)x[11]) : 0);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[10] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)(0xffffULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 16));
L_4e4d28:;
  x[10] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[10] = x[23] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 3);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2718UL)), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[8] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[16] * (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14] * (uint32_t)x[16]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[15] * (uint32_t)x[16]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (18))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[14] * (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (20))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[16] * (uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (26))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (28))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12] * (uint32_t)x[14]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8] * (uint32_t)x[15]);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[16] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[11] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[12] + (255));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[10] + (255));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
L_4e4de8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[23] + (54))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (52))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (48))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (50))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (52))), 2); x[13] = (uint64_t)t; }
  x[3] = x[29] + (-100);
  x[0] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  x[2] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  x[4] = x[29] + (-104);
  x[5] = x[29] + (-108);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (120))), 1); x[9] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[20] & 0xffULL);
  x[11] = (uint32_t)((uint32_t)x[19] & 0xffULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-108))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[0] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[27] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (120))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((sp + (120))) + 4), &t, 4); }
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xff00ULL) | (((uint32_t)x[11] << 8) & 0xff00ULL));
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xff0000ULL) | (((uint32_t)x[12] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10] * (uint32_t)x[9]);
  x[5] = x[29] + (-136);
  x[4] = (uint32_t)(0ULL);
  x[6] = (uint32_t)((uint32_t)x[26]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (116))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-132))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (121))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (121))), &t, 1); }
  if (!fz) goto L_4e4eb8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (120))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (120))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (22))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fc || fz)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8] + 1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (120))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (23))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (121))), &t, 1); }
L_4e4eb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[19]);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (88))), &t, 4); }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_4e4ee8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-100))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-104))), &t, 2); }
L_4e4ee8:;
  x[19] = (uint32_t)((uint32_t)x[27] & 0xffULL);
  x[28] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  x[22] = (uint32_t)((uint32_t)x[20] & 0xffULL);
  x[24] = (uint32_t)((uint32_t)x[22]);
  x[25] = (uint32_t)((uint32_t)x[28]);
  x[21] = (uint32_t)((uint32_t)x[19]);
  x[20] = (uint32_t)(0x38ULL);
  goto L_4e4f54;
L_4e4f08:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-108))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 2); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[5] = (uint64_t)t; }
  x[4] = (uint32_t)(0ULL);
  x[6] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 2); x[9] = (uint64_t)t; }
L_4e4f30:;
  x[26] = (uint32_t)((uint32_t)x[27]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-100))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-104))), &t, 2); }
L_4e4f3c:;
  x[20] = x[20] + (8);
  x[21] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[19]);
  x[25] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[28]);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x68ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[22]);
  if (fz) goto L_4e50f8;
L_4e4f54:;
  x[8] = x[23] + x[20];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4e4f3c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_4e4fbc;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (116))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[24] >> 3));
  x[9] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[25] >> 3));
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[21] >> 3));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[11] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[10] = (uint32_t)((uint32_t)x[8] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[12] = (uint32_t)((uint32_t)x[11] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 2));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  goto L_4e500c;
L_4e4fbc:;
  x[10] = (uint32_t)(0x4925ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x24920000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[24] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[25] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[8] = x[8] >> 32;
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[21] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[9] = x[9] >> 32;
  x[11] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[8]);
  x[10] = x[10] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] >> 1));
  x[11] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[11] >> 1));
  x[11] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[11] >> 1));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (124))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[8] >> 2));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (120))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[9] >> 2));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (116))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[11] >> 2));
L_4e500c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[13] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[10] = x[23] + x[20];
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (48))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (50))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (52))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[10] = (uint64_t)t; }
  x[3] = x[29] + (-112);
  x[0] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[2] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  x[4] = x[29] + (-116);
  x[5] = x[29] + (-108);
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_4e4f08;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 4), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-112))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-116))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1384))), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] << 16);
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  x[13] = x[11] + (40);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[11] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[11] + (24))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[16]);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[11] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[11] + (32))) + 4), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[13] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[11] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[11] + (8))) + 4), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[16]);
  x[12] = x[14] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[11] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[11] + (16))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[10] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[12]), &t, 8); }
  goto L_4e4f30;
L_4e50f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (122))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4e510c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 0), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 4), 4); x[28] = (uint64_t)t; }
  goto L_4e5350;
L_4e510c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (116))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (114))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (88))), 4); x[28] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e534c;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffeULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (122))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (32))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (34))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (123))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (48))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (50))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (36))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (52))), 2); x[13] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)(0xc0ULL);
  x[27] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[13]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 1); }
  x[8] = (uint32_t)(0x40ULL);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  x[4] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  x[8] = (uint32_t)(0x20ULL);
  x[0] = (uint32_t)(0ULL);
  x[1] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(sp), &t, 2); }
  x[5] = (uint64_t)&LIFT_DATA_AT(0x911c54UL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0x911c70UL);
  x[7] = (uint64_t)&LIFT_DATA_AT(0x911c4cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x516378UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_TexturePartycleiP11CHAR_ACTIONiiiPK14tagTexPartyclePK9STAND_TEXPKN8xpLibgte7SVECTOREshhh
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[26] = (uint64_t)t; }
  if (x[26] != 0) goto L_4e51d0;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[26] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[19]), &t, 8); }
L_4e51d0:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32349cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase30addBattleFirstSummon1seCounterEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[26] = (uint64_t)t; }
  if (x[26] != 0) goto L_4e51f8;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[26] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[19]), &t, 8); }
L_4e51f8:;
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3234acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase30getBattleFirstSummon1seCounterEv
  x[8] = (uint32_t)((uint32_t)x[0] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[0]));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffcULL);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e5234;
  x[0] = (uint32_t)(0x87ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[27]);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
L_4e5234:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 4), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[26] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e5344;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[15] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (4))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4e4bf4;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (2208))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[20] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[19] = (uint32_t)(int32_t)t; }
  if (x[20] == 0) goto L_4e52b4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e5298;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
L_4e5298:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_4e52b4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_4e5300;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4578UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(((uint32_t)x[19]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[19]) : 0);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  x[9] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 2); }
  x[9] = (uint32_t)(0x30ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (66))), &t, 1); }
  x[9] = (uint32_t)(0xd01ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x25190000ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (56))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (78))), &t, 2); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (72))), &t, 8); }
L_4e5300:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50f3e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_CharActiveStateP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2154))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2208))), 1); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0x60ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & 0xffULL) << 8);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)(0xaaabULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (2154))), &t, 2); }
  x[8] = x[9] >> 33;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (78))), &t, 2); }
L_4e5344:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[15] = (uint64_t)t; }
  goto L_4e4bf4;
L_4e534c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[22] = (uint64_t)t; }
L_4e5350:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 4), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[26] = (uint64_t)t; }
  goto L_4e4bf4;
L_4e535c:;
  x[28] = (uint32_t)(0ULL);
L_4e5360:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_4e53b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[4] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[22] = (uint64_t)t; }
  x[9] = x[22] + (16);
  x[0] = x[22];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  x[22] = (x[22] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[10]), &t, 8); }
L_4e53b8:;
  if ((uint32_t)x[28] != 0) goto L_4e53fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[19] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (2154))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4e53fc;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_4e53fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e5430;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (304);
  return lift_x01{x[0], x[1]};
L_4e5430:;
  abort();
  goto L_4e5438;
L_4e5438:;
  x[19] = x[0];
  x[0] = x[26];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4e4b0c(0x4e4b0cUL, (void *)&asm_4e4b0c);
