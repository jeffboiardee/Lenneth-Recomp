#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap7DispMapEv @ 0x4d54a4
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

static lift_x01 asm_4d54a4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-336);
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  x[29] = sp + (320);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)(0x40b3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4d762c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (832))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (836))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (812))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (820))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[10] + (4095));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  x[8] = (uint32_t)(0x1400ULL);
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[10] + (-1024));
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (52))), &t, 4); }
  if ((fn == fv)) goto L_4d7568;
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (808))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (816))), 4); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (8))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[9] + (-1024));
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp), &t, 8); }
  x[22] = (uint32_t)(0x6ULL);
  x[23] = (uint32_t)(0x45800000ULL);
  x[27] = (uint32_t)(0x39800000ULL);
  x[14] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[16] = (uint32_t)((uint32_t)x[13] & 0xfffULL);
  x[21] = (uint32_t)(0x43d40000ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4d55b0;
L_4d5598:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (4096));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4d7560;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4d5598;
L_4d55b0:;
  x[8] = (uint32_t)((uint32_t)x[12] >> 9);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[9] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[8] & 0x38ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((sp + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (60))) + 4), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((sp + (88))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (56))), &t, 4); }
  goto L_4d5620;
L_4d55e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0138UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
L_4d55f4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (60))) + 0), 4); x[17] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (60))) + 4), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 4), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 4), 4); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[0] = (uint64_t)t; }
  x[8] = x[8] - x[10];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
L_4d5614:;
  x[26] = (uint32_t)((uint32_t)x[26] + (4096));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4d5598;
L_4d5620:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[26] >> 12) & 0x7ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[17]);
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 8); x[25] = (uint64_t)t; }
  if (x[25] == 0) goto L_4d5614;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (816))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[16]);
  x[28] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4d5614;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (18))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (808))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4d5614;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (820))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4d5614;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (812))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4d5614;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[0] = sp + (128);
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (128))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13ReadRotMatrixEPNS_6MATRIXE
  x[0] = sp + (124);
  x[1] = sp + (120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f53a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_ReadGeomOffsetEPiS0_
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 4); v[10] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 4), 4); v[9] = (u128)t; }
  x[0] = sp + (116);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f53c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_ReadGeomScreenEPi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (116))), 4); v[11] = (u128)t; }
  x[0] = (uint32_t)(0x1bULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f56f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13GteGetCtrlRegEi
  x[19] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x1cULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f56f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13GteGetCtrlRegEi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (116))), 4); x[24] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0138UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[10] + x[8];
  if ((fn != fv)) goto L_4d7550;
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[9] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (100))), &t, 4); }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[10] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (92))), &t, 4); }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[11] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (104))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[24] + 1) : (uint64_t)(uint32_t)x[24]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[11] = (uint64_t)t; }
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 1));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[28]));
  v[15] = lift_fbits((float)((int32_t)(uint32_t)x[19]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (962))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (961))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (960))), 1); x[16] = (uint64_t)t; }
  x[11] = x[25] + x[12];
  x[12] = (uint32_t)((uint32_t)x[13] << 4);
  v[29] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (48))), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[14] << 4);
  x[30] = (uint32_t)((uint32_t)x[16] << 4);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  x[24] = (uint32_t)(0x43700000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((sp + (84))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[15] & 0xffffffffULL)); memcpy((void *)((sp + (96))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[29] & 0xffffffffULL)); memcpy((void *)(((sp + (108))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((sp + (108))) + 4), &t, 4); }
  goto L_4d579c;
L_4d5788:;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (20);
  if ((fz || fn != fv)) goto L_4d55e4;
L_4d579c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11]) + 0), 4); x[17] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11]) + 4), 4); x[15] = (uint64_t)t; }
  x[16] = x[25] + x[16];
  x[17] = x[25] + x[17];
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((uint32_t)x[10] == 0) goto L_4d5884;
  if ((fn != fv)) goto L_4d58e0;
  x[1] = x[0];
  goto L_4d57e4;
L_4d57c0:;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  v[0] = lift_fbits((lift_f32(v[1]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[29])));
L_4d57cc:;
  x[15] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[1] + (12))), &t, 4); }
  x[17] = x[17] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[1] + (16);
  if ((fz || fn != fv)) goto L_4d58e0;
L_4d57e4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[2] = (uint64_t)t; }
  x[2] = x[16] + x[2] * x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[2]), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (2))), 2); v[1] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (4))), 2); x[2] = (uint32_t)(int32_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[6]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[8]) + lift_f32(v[1])));
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[2]));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[3]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[4]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[1]), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[1] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[1] + (4))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); x[5] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (142))), 2); x[6] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); x[7] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); v[0] = (u128)t; }
  x[3] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[6] * (uint32_t)x[4]);
  x[2] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[7] * (uint32_t)x[2]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[2]));
  v[4] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[0]) - lift_f32(v[15])));
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = (u128)(uint64_t)(0ULL);
  if ((!fc || fz)) goto L_4d57cc;
  { double a = lift_f32(v[1]), b = lift_f32(v[29]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d57c0;
  x[2] = (uint32_t)(0x45800000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[2]);
  goto L_4d57cc;
L_4d5884:;
  if ((fn != fv)) goto L_4d58e0;
  x[1] = x[0];
L_4d588c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[2] = (uint64_t)t; }
  x[17] = x[17] + (2);
  x[15] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[16] + x[2] * x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[2]), 2); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[6]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[1]), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (2))), 2); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[1] + (4))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4))), 2); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[1] + (12))), &t, 4); }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[1] + (8))), &t, 4); }
  x[1] = x[1] + (16);
  if ((!fz && fn == fv)) goto L_4d588c;
L_4d58e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 4); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (12))), 2); x[16] = (uint64_t)t; }
  x[15] = x[25] + x[15];
  if ((uint32_t)x[16] != 0) goto L_4d5928;
L_4d58f0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] != 0) goto L_4d5f58;
L_4d58f8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (14))), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] != 0) goto L_4d65a0;
L_4d5900:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (18))), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] == 0) goto L_4d5788;
  x[15] = x[15] + (13);
  goto L_4d6d6c;
L_4d5910:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
L_4d5914:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); v[29] = (u128)t; }
L_4d5918:;
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[15] + (16);
  if ((fz || fn != fv)) goto L_4d58f0;
L_4d5928:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (15))), 1); x[3] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  x[5] = x[0] + (x[17] << 4);
  x[2] = x[5];
  x[1] = x[0] + (x[4] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2] + (12)), 4); v[7] = (u128)t; }
  x[2] = x[2] + (12);
  x[17] = x[0] + (x[3] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1] + (12)), 4); v[17] = (u128)t; }
  x[1] = x[1] + (12);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17] + (12)), 4); v[16] = (u128)t; }
  x[17] = x[17] + (12);
  { double a = lift_f32(v[7]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d5974;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[17]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d5974;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[16]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d5918;
L_4d5974:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (142))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5]) + 0), 4); v[22] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5]) + 4), 4); v[23] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); v[21] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[18] = lift_fbits((lift_f32(v[22]) * lift_f32(v[5])));
  v[19] = lift_fbits((lift_f32(v[23]) * lift_f32(v[4])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[19])));
  v[19] = lift_fbits((lift_f32(v[21]) * lift_f32(v[1])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[19])));
  v[19] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[18] = lift_fbits((lift_f32(v[18]) * lift_f32(v[19])));
  v[24] = lift_fbits((lift_f32(v[18]) + lift_f32(v[0])));
  { double a = lift_f32(v[24]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d5918;
  x[4] = x[0] + (x[4] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4]) + 0), 4); v[30] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4]) + 4), 4); v[31] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (8))), 4); v[28] = (u128)t; }
  v[27] = (u128)(uint64_t)((uint32_t)x[27]);
  v[18] = lift_fbits((lift_f32(v[30]) * lift_f32(v[5])));
  v[19] = lift_fbits((lift_f32(v[31]) * lift_f32(v[4])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[19])));
  v[19] = lift_fbits((lift_f32(v[28]) * lift_f32(v[1])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[19])));
  v[18] = lift_fbits((lift_f32(v[18]) * lift_f32(v[27])));
  v[25] = lift_fbits((lift_f32(v[18]) + lift_f32(v[0])));
  { double a = lift_f32(v[25]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d5918;
  x[3] = x[0] + (x[3] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3]) + 0), 4); v[10] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3]) + 4), 4); v[11] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (8))), 4); v[9] = (u128)t; }
  v[29] = (u128)(uint64_t)((uint32_t)x[27]);
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[11]) * lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[5]) + lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[4]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[29])));
  v[26] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { double a = lift_f32(v[26]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d5914;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (130))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (132))), 2); v[18] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 4), 4); v[13] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[22]) * lift_f32(v[19])));
  v[20] = lift_fbits((lift_f32(v[23]) * lift_f32(v[4])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  v[15] = lift_fbits((lift_f32(v[30]) * lift_f32(v[19])));
  v[20] = lift_fbits((lift_f32(v[1]) + lift_f32(v[20])));
  v[1] = lift_fbits((lift_f32(v[31]) * lift_f32(v[4])));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((lift_f32(v[10]) * lift_f32(v[19])));
  v[4] = lift_fbits((lift_f32(v[11]) * lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[19]) + lift_f32(v[4])));
  v[19] = lift_fbits((lift_f32(v[21]) * lift_f32(v[18])));
  v[15] = lift_fbits((lift_f32(v[15]) + lift_f32(v[1])));
  v[19] = lift_fbits((lift_f32(v[20]) + lift_f32(v[19])));
  v[20] = lift_fbits((lift_f32(v[28]) * lift_f32(v[18])));
  v[18] = lift_fbits((lift_f32(v[9]) * lift_f32(v[18])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); v[2] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[27]);
  v[20] = lift_fbits((lift_f32(v[15]) + lift_f32(v[20])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[18])));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[18] = lift_fbits((lift_f32(v[19]) * lift_f32(v[27])));
  v[19] = lift_fbits((lift_f32(v[20]) * lift_f32(v[29])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[1])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[0])));
  v[19] = lift_fbits((lift_f32(v[19]) + lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[4]) + lift_f32(v[0])));
  v[4] = lift_fbits((lift_f32(v[18]) * lift_f32(v[2])));
  v[18] = lift_fbits((lift_f32(v[19]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (134))), 2); v[14] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (136))), 2); v[12] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (138))), 2); v[5] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[4]) / lift_f32(v[24])));
  v[18] = lift_fbits((lift_f32(v[18]) / lift_f32(v[25])));
  v[20] = lift_fbits((lift_f32(v[4]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[26])));
  v[19] = lift_fbits((lift_f32(v[18]) + lift_f32(v[2])));
  { double a = lift_f32(v[20]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[18] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  if (!fn) goto L_4d5b0c;
  { double a = lift_f32(v[19]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d5b0c;
  { double a = lift_f32(v[18]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d5910;
L_4d5b0c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[20]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d5b34;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[19]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d5b34;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[18]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4d5914;
L_4d5b34:;
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[14] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[12] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[12] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[12] = lift_fbits((float)((int32_t)(uint64_t)(v[12] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[22] = lift_fbits((lift_f32(v[22]) * lift_f32(v[4])));
  v[23] = lift_fbits((lift_f32(v[23]) * lift_f32(v[12])));
  v[30] = lift_fbits((lift_f32(v[30]) * lift_f32(v[4])));
  v[31] = lift_fbits((lift_f32(v[31]) * lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
  v[10] = lift_fbits((lift_f32(v[11]) * lift_f32(v[12])));
  v[21] = lift_fbits((lift_f32(v[21]) * lift_f32(v[5])));
  v[28] = lift_fbits((lift_f32(v[28]) * lift_f32(v[5])));
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[22] = lift_fbits((lift_f32(v[22]) + lift_f32(v[23])));
  v[23] = lift_fbits((lift_f32(v[30]) + lift_f32(v[31])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[10])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); v[2] = (u128)t; }
  v[21] = lift_fbits((lift_f32(v[22]) + lift_f32(v[21])));
  v[22] = lift_fbits((lift_f32(v[23]) + lift_f32(v[28])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[5])));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[13] & 0xffffffffULL)));
  v[5] = lift_fbits((lift_f32(v[21]) * lift_f32(v[27])));
  v[21] = lift_fbits((lift_f32(v[22]) * lift_f32(v[29])));
  v[1] = lift_fbits((lift_f32(v[4]) * lift_f32(v[1])));
  v[4] = lift_fbits((lift_f32(v[5]) + lift_f32(v[0])));
  v[5] = lift_fbits((lift_f32(v[21]) + lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[4]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[5]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[24])));
  v[4] = lift_fbits((lift_f32(v[4]) / lift_f32(v[25])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[26])));
  v[23] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[22] = lift_fbits((lift_f32(v[4]) + lift_f32(v[2])));
  { double a = lift_f32(v[23]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[21] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  if (!fn) goto L_4d5be8;
  { double a = lift_f32(v[22]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d5be8;
  { double a = lift_f32(v[21]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d5914;
L_4d5be8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); v[29] = (u128)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[23]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d5c10;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[22]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d5c10;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[21]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4d5918;
L_4d5c10:;
  v[0] = lift_fbits((lift_f32(v[19]) - lift_f32(v[20])));
  v[1] = lift_fbits((lift_f32(v[22]) - lift_f32(v[23])));
  v[4] = lift_fbits((lift_f32(v[18]) - lift_f32(v[20])));
  v[5] = lift_fbits((lift_f32(v[21]) - lift_f32(v[23])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_4d5918;
  v[0] = lift_fbits((lift_f32(v[24]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[25]) - lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[26]) - lift_f32(v[3])));
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  x[3] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[5]);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x108ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4d5918;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); v[0] = (u128)t; }
  { double a = lift_f32(v[7]), b = lift_f32(v[17]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits((fn) ? lift_f32(v[17]) : lift_f32(v[7]));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (28))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[4]));
  x[12] = (uint32_t)(0xaaabULL);
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[16])));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); v[0] = (u128)t; }
  { double a = lift_f32(v[16]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[4] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[4]));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (48))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); v[0] = (u128)t; }
  x[5] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[3] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[12] = (uint32_t)(0x47ffULL);
  x[5] = x[5] >> 35;
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (52))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(0x5ffULL);
  x[3] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[5]));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (68))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (72))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 2); x[6] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 2); x[6] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (16))), &t, 4); }
  if ((fn != fv)) goto L_4d5ec4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[13] = (uint64_t)t; }
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[6] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[7] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[5]);
  x[5] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[5]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[4]), 8); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (104))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (105))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (106))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); v[0] = (u128)t; }
  x[5] = (uint32_t)(0x601ULL);
  x[3] = x[5] - x[3];
  x[3] = x[4] + (x[3] << 3);
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[5] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[4]);
  x[6] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[4]);
  x[4] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[4]);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[4] = (uint32_t)((uint32_t)x[4] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (116))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (117))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[8] + (118))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); v[0] = (u128)t; }
  x[12] = (uint32_t)(0x72ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (107))), &t, 1); }
  x[19] = (uint32_t)(0xffULL);
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[5] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[4]);
  x[6] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[4]);
  x[4] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[4]);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[4] = (uint32_t)((uint32_t)x[4] >> 16);
  x[12] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (131))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (119))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (108))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (108))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (120))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[22] & 0xffffffffULL)); memcpy((void *)(((x[8] + (120))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[18] & 0xffffffffULL)); memcpy((void *)(((x[8] + (132))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (132))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (128))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (129))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[8] + (130))), &t, 1); }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x80000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (x[12] << 0))), 8); x[4] = (uint64_t)t; }
  x[5] = x[8];
  x[28] = (uint32_t)(0x1000ULL);
  x[13] = (uint32_t)(0x74ULL);
  x[6] = x[4] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[5] + (96)), &t, 8); }
  x[5] = x[5] + (96);
  x[5] = (x[5] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[3] + (x[12] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (13))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (14))), 1); x[5] = (uint64_t)t; }
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[6] = (uint32_t)((uint32_t)x[28] - (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[2]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (8))), &t, 1); }
  x[7] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[4]);
  x[6] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[5]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 12);
  x[6] = (uint32_t)((uint32_t)x[6] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (10))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); v[0] = (u128)t; }
  x[14] = (uint32_t)((uint32_t)x[30]);
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[1] = (uint32_t)((uint32_t)x[28] - (uint32_t)x[1]);
  x[6] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[2]);
  x[7] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[4]);
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[6] >> 12);
  x[7] = (uint32_t)((uint32_t)x[7] >> 12);
  x[1] = (uint32_t)((uint32_t)x[1] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (36))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (37))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (38))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (39))), &t, 1); }
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[17] = (uint32_t)((uint32_t)x[28] - (uint32_t)x[17]);
  x[1] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[4]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[1] >> 12);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  x[17] = (uint32_t)((uint32_t)x[17] >> 12);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (84))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (76))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (92))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[22] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[18] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (56))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (57))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (58))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (x[12] << 0))), 8); x[17] = (uint64_t)t; }
  x[1] = x[8] + (144);
  x[2] = x[17] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[3] + (x[12] << 0))), &t, 8); }
  x[8] = x[1];
  goto L_4d5918;
L_4d5ec4:;
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[22] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[18] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 4); x[17] = (uint64_t)t; }
  x[12] = (uint32_t)(0x74ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (84))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (56))), &t, 4); }
  x[17] = (uint32_t)(0xffULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (76))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (92))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (39))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[17] = (uint64_t)t; }
  x[1] = (uint32_t)(0x601ULL);
  x[1] = x[1] - x[3];
  x[12] = (uint32_t)(0x80ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[17]), 8); x[17] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x80000ULL);
  x[17] = x[17] + (x[1] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (x[12] << 0))), 8); x[1] = (uint64_t)t; }
  x[2] = x[1] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[8]), &t, 8); }
  x[2] = x[8] + (96);
  x[8] = (x[8] & ~0x3ULL) | ((x[1] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[17] + (x[12] << 0))), &t, 8); }
  x[8] = x[2];
  goto L_4d5918;
L_4d5f40:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
L_4d5f44:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); v[29] = (u128)t; }
L_4d5f48:;
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[15] + (24);
  if ((fz || fn != fv)) goto L_4d58f8;
L_4d5f58:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (15))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (19))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (23))), 1); x[3] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  x[5] = x[0] + (x[17] << 4);
  x[2] = x[5];
  x[1] = x[0] + (x[4] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2] + (12)), 4); v[7] = (u128)t; }
  x[2] = x[2] + (12);
  x[17] = x[0] + (x[3] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1] + (12)), 4); v[17] = (u128)t; }
  x[1] = x[1] + (12);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17] + (12)), 4); v[16] = (u128)t; }
  x[17] = x[17] + (12);
  { double a = lift_f32(v[7]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d5fa4;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[17]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d5fa4;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[16]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d5f48;
L_4d5fa4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (142))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5]) + 0), 4); v[22] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5]) + 4), 4); v[23] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); v[21] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[18] = lift_fbits((lift_f32(v[22]) * lift_f32(v[5])));
  v[19] = lift_fbits((lift_f32(v[23]) * lift_f32(v[4])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[19])));
  v[19] = lift_fbits((lift_f32(v[21]) * lift_f32(v[1])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[19])));
  v[19] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[18] = lift_fbits((lift_f32(v[18]) * lift_f32(v[19])));
  v[24] = lift_fbits((lift_f32(v[18]) + lift_f32(v[0])));
  { double a = lift_f32(v[24]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d5f48;
  x[4] = x[0] + (x[4] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4]) + 0), 4); v[30] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4]) + 4), 4); v[31] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (8))), 4); v[28] = (u128)t; }
  v[27] = (u128)(uint64_t)((uint32_t)x[27]);
  v[18] = lift_fbits((lift_f32(v[30]) * lift_f32(v[5])));
  v[19] = lift_fbits((lift_f32(v[31]) * lift_f32(v[4])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[19])));
  v[19] = lift_fbits((lift_f32(v[28]) * lift_f32(v[1])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[19])));
  v[18] = lift_fbits((lift_f32(v[18]) * lift_f32(v[27])));
  v[25] = lift_fbits((lift_f32(v[18]) + lift_f32(v[0])));
  { double a = lift_f32(v[25]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d5f48;
  x[3] = x[0] + (x[3] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3]) + 0), 4); v[10] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3]) + 4), 4); v[11] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (8))), 4); v[9] = (u128)t; }
  v[29] = (u128)(uint64_t)((uint32_t)x[27]);
  v[5] = lift_fbits((lift_f32(v[10]) * lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[11]) * lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[5]) + lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[9]) * lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[4]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[29])));
  v[26] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { double a = lift_f32(v[26]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d5f44;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (130))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (132))), 2); v[18] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 4), 4); v[13] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[19] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[22]) * lift_f32(v[19])));
  v[20] = lift_fbits((lift_f32(v[23]) * lift_f32(v[4])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  v[15] = lift_fbits((lift_f32(v[30]) * lift_f32(v[19])));
  v[20] = lift_fbits((lift_f32(v[1]) + lift_f32(v[20])));
  v[1] = lift_fbits((lift_f32(v[31]) * lift_f32(v[4])));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[19] = lift_fbits((lift_f32(v[10]) * lift_f32(v[19])));
  v[4] = lift_fbits((lift_f32(v[11]) * lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[19]) + lift_f32(v[4])));
  v[19] = lift_fbits((lift_f32(v[21]) * lift_f32(v[18])));
  v[15] = lift_fbits((lift_f32(v[15]) + lift_f32(v[1])));
  v[19] = lift_fbits((lift_f32(v[20]) + lift_f32(v[19])));
  v[20] = lift_fbits((lift_f32(v[28]) * lift_f32(v[18])));
  v[18] = lift_fbits((lift_f32(v[9]) * lift_f32(v[18])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); v[2] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[27]);
  v[20] = lift_fbits((lift_f32(v[15]) + lift_f32(v[20])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[18])));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[18] = lift_fbits((lift_f32(v[19]) * lift_f32(v[27])));
  v[19] = lift_fbits((lift_f32(v[20]) * lift_f32(v[29])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[1])));
  v[18] = lift_fbits((lift_f32(v[18]) + lift_f32(v[0])));
  v[19] = lift_fbits((lift_f32(v[19]) + lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[4]) + lift_f32(v[0])));
  v[4] = lift_fbits((lift_f32(v[18]) * lift_f32(v[2])));
  v[18] = lift_fbits((lift_f32(v[19]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (134))), 2); v[14] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (136))), 2); v[12] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (138))), 2); v[5] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[4]) / lift_f32(v[24])));
  v[18] = lift_fbits((lift_f32(v[18]) / lift_f32(v[25])));
  v[20] = lift_fbits((lift_f32(v[4]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[26])));
  v[19] = lift_fbits((lift_f32(v[18]) + lift_f32(v[2])));
  { double a = lift_f32(v[20]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[18] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  if (!fn) goto L_4d613c;
  { double a = lift_f32(v[19]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d613c;
  { double a = lift_f32(v[18]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d5f40;
L_4d613c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[20]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d6164;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[19]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d6164;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[18]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4d5f44;
L_4d6164:;
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[14] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[12] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[12] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[12] = lift_fbits((float)((int32_t)(uint64_t)(v[12] & 0xffffffffULL)));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[22] = lift_fbits((lift_f32(v[22]) * lift_f32(v[4])));
  v[23] = lift_fbits((lift_f32(v[23]) * lift_f32(v[12])));
  v[30] = lift_fbits((lift_f32(v[30]) * lift_f32(v[4])));
  v[31] = lift_fbits((lift_f32(v[31]) * lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[10]) * lift_f32(v[4])));
  v[10] = lift_fbits((lift_f32(v[11]) * lift_f32(v[12])));
  v[21] = lift_fbits((lift_f32(v[21]) * lift_f32(v[5])));
  v[28] = lift_fbits((lift_f32(v[28]) * lift_f32(v[5])));
  v[5] = lift_fbits((lift_f32(v[9]) * lift_f32(v[5])));
  v[22] = lift_fbits((lift_f32(v[22]) + lift_f32(v[23])));
  v[23] = lift_fbits((lift_f32(v[30]) + lift_f32(v[31])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[10])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); v[2] = (u128)t; }
  v[21] = lift_fbits((lift_f32(v[22]) + lift_f32(v[21])));
  v[22] = lift_fbits((lift_f32(v[23]) + lift_f32(v[28])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[5])));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[13] & 0xffffffffULL)));
  v[5] = lift_fbits((lift_f32(v[21]) * lift_f32(v[27])));
  v[21] = lift_fbits((lift_f32(v[22]) * lift_f32(v[29])));
  v[1] = lift_fbits((lift_f32(v[4]) * lift_f32(v[1])));
  v[4] = lift_fbits((lift_f32(v[5]) + lift_f32(v[0])));
  v[5] = lift_fbits((lift_f32(v[21]) + lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[4]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[5]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[24])));
  v[4] = lift_fbits((lift_f32(v[4]) / lift_f32(v[25])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[26])));
  v[23] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[22] = lift_fbits((lift_f32(v[4]) + lift_f32(v[2])));
  { double a = lift_f32(v[23]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[21] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  if (!fn) goto L_4d6218;
  { double a = lift_f32(v[22]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d6218;
  { double a = lift_f32(v[21]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d5f44;
L_4d6218:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); v[29] = (u128)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[23]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d6240;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[22]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d6240;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[21]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4d5f48;
L_4d6240:;
  v[0] = lift_fbits((lift_f32(v[19]) - lift_f32(v[20])));
  v[1] = lift_fbits((lift_f32(v[22]) - lift_f32(v[23])));
  v[4] = lift_fbits((lift_f32(v[18]) - lift_f32(v[20])));
  v[5] = lift_fbits((lift_f32(v[21]) - lift_f32(v[23])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_4d5f48;
  v[0] = lift_fbits((lift_f32(v[24]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[25]) - lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[26]) - lift_f32(v[3])));
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  x[3] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[5]);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x108ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4d5f48;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); v[0] = (u128)t; }
  { double a = lift_f32(v[7]), b = lift_f32(v[17]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits((fn) ? lift_f32(v[17]) : lift_f32(v[7]));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (28))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[4]));
  x[12] = (uint32_t)(0xaaabULL);
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[16])));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); v[0] = (u128)t; }
  { double a = lift_f32(v[16]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[4] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[4]));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (48))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); v[0] = (u128)t; }
  x[5] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[3] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[12] = (uint32_t)(0x47ffULL);
  x[5] = x[5] >> 35;
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (52))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(0x5ffULL);
  x[3] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[5]));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (68))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (72))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 2); x[6] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 2); x[6] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (16))), &t, 4); }
  if ((fn != fv)) goto L_4d6508;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[4] = (uint64_t)t; }
  x[12] = (uint32_t)(0x72ULL);
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[6] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[4]), 8); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (104))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[14] = (uint64_t)t; }
  x[7] = (uint32_t)(0xffULL);
  x[19] = (uint32_t)(0x1000ULL);
  x[6] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[5]);
  x[5] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (105))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (106))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); v[0] = (u128)t; }
  x[5] = (uint32_t)(0x601ULL);
  x[3] = x[5] - x[3];
  x[3] = x[4] + (x[3] << 3);
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[5] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[4]);
  x[6] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[4]);
  x[4] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[4]);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[4] = (uint32_t)((uint32_t)x[4] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (116))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (117))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[8] + (118))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); v[0] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (107))), &t, 1); }
  x[12] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (131))), &t, 1); }
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[5] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[4]);
  x[6] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[4]);
  x[4] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[4]);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[4] = (uint32_t)((uint32_t)x[4] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (119))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (108))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (108))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (120))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[22] & 0xffffffffULL)); memcpy((void *)(((x[8] + (120))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[18] & 0xffffffffULL)); memcpy((void *)(((x[8] + (132))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (132))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (128))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (129))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[8] + (130))), &t, 1); }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x80000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (x[12] << 0))), 8); x[4] = (uint64_t)t; }
  x[5] = x[8];
  x[13] = (uint32_t)(0x74ULL);
  x[6] = x[4] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[5] + (96)), &t, 8); }
  x[5] = x[5] + (96);
  x[5] = (x[5] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[3] + (x[12] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (13))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (14))), 1); x[5] = (uint64_t)t; }
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[6] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[6]);
  x[2] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[2]);
  x[4] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[4]);
  x[5] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  x[4] = (uint32_t)((uint32_t)x[4] >> 12);
  x[5] = (uint32_t)((uint32_t)x[5] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[8] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (10))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (17))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (18))), 1); x[4] = (uint64_t)t; }
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[5] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[2]);
  x[4] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[4]);
  x[1] = (uint32_t)((uint32_t)x[1] >> 12);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  x[4] = (uint32_t)((uint32_t)x[4] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (36))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (37))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[8] + (38))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (20))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (21))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (22))), 1); x[4] = (uint64_t)t; }
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[17] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[17]);
  x[1] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[2]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[4]);
  x[1] = (uint32_t)((uint32_t)x[1] >> 12);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  x[17] = (uint32_t)((uint32_t)x[17] >> 12);
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[22] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[18] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (39))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (84))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (76))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (92))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (56))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (57))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (58))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (x[12] << 0))), 8); x[17] = (uint64_t)t; }
  x[1] = x[8] + (144);
  x[2] = x[17] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[3] + (x[12] << 0))), &t, 8); }
  x[8] = x[1];
  goto L_4d5f48;
L_4d6508:;
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[22] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[18] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 4); x[17] = (uint64_t)t; }
  x[12] = (uint32_t)(0x74ULL);
  x[1] = (uint32_t)(0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (20))), 4); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (39))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (84))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (76))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (92))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (56))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[17] = (uint64_t)t; }
  x[1] = (uint32_t)(0x601ULL);
  x[1] = x[1] - x[3];
  x[12] = (uint32_t)(0x80ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[17]), 8); x[17] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x80000ULL);
  x[17] = x[17] + (x[1] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (x[12] << 0))), 8); x[1] = (uint64_t)t; }
  x[2] = x[1] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[8]), &t, 8); }
  x[2] = x[8] + (96);
  x[8] = (x[8] & ~0x3ULL) | ((x[1] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[17] + (x[12] << 0))), &t, 8); }
  x[8] = x[2];
  goto L_4d5f48;
L_4d658c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
L_4d6590:;
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[15] + (20);
  if ((fz || fn != fv)) goto L_4d5900;
L_4d65a0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (13))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (14))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (15))), 1); x[4] = (uint64_t)t; }
  x[7] = x[0] + (x[17] << 4);
  x[3] = x[7];
  x[2] = x[0] + (x[6] << 4);
  x[1] = x[0] + (x[5] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[3] + (12)), 4); v[17] = (u128)t; }
  x[3] = x[3] + (12);
  x[17] = x[0] + (x[4] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2] + (12)), 4); v[18] = (u128)t; }
  x[2] = x[2] + (12);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1] + (12)), 4); v[16] = (u128)t; }
  x[1] = x[1] + (12);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17] + (12)), 4); v[7] = (u128)t; }
  x[17] = x[17] + (12);
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[17]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d6604;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[18]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d6604;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[16]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d6604;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[7]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d6590;
L_4d6604:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (142))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[7]) + 0), 4); v[23] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[7]) + 4), 4); v[24] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[7] + (8))), 4); v[19] = (u128)t; }
  v[25] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[27] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[30] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[31] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[23]) * lift_f32(v[27])));
  v[1] = lift_fbits((lift_f32(v[24]) * lift_f32(v[30])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[19]) * lift_f32(v[31])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[26] = lift_fbits((lift_f32(v[0]) + lift_f32(v[25])));
  { double a = lift_f32(v[26]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d6590;
  x[6] = x[0] + (x[6] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[6]) + 0), 4); v[14] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[6]) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[6] + (8))), 4); v[21] = (u128)t; }
  v[20] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((lift_f32(v[14]) * lift_f32(v[27])));
  v[4] = lift_fbits((lift_f32(v[1]) * lift_f32(v[30])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[21]) * lift_f32(v[31])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[20])));
  v[28] = lift_fbits((lift_f32(v[0]) + lift_f32(v[25])));
  { double a = lift_f32(v[28]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d6590;
  x[5] = x[0] + (x[5] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5]) + 0), 4); v[12] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5]) + 4), 4); v[13] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); v[11] = (u128)t; }
  v[22] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((lift_f32(v[12]) * lift_f32(v[27])));
  v[4] = lift_fbits((lift_f32(v[13]) * lift_f32(v[30])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[11]) * lift_f32(v[31])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[22])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[25])));
  { double a = lift_f32(v[0]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d6590;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 4), 4); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (130))), 2); v[9] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (134))), 2); v[10] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (80))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (132))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (136))), 2); v[15] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[9] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[9] = r; }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (72))), &t, 8); }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[10] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[10] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[15] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[15] = lift_fbits((float)((int32_t)(uint64_t)(v[9] & 0xffffffffULL)));
  v[10] = lift_fbits((float)((int32_t)(uint64_t)(v[10] & 0xffffffffULL)));
  v[29] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[23]) * lift_f32(v[10])));
  v[9] = v[0];
  v[0] = lift_fbits((lift_f32(v[24]) * lift_f32(v[29])));
  v[23] = lift_fbits((lift_f32(v[23]) * lift_f32(v[5])));
  v[24] = lift_fbits((lift_f32(v[24]) * lift_f32(v[15])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[14]) * lift_f32(v[10])));
  v[23] = lift_fbits((lift_f32(v[23]) + lift_f32(v[24])));
  v[24] = lift_fbits((lift_f32(v[1]) * lift_f32(v[29])));
  v[14] = lift_fbits((lift_f32(v[14]) * lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[15])));
  v[24] = lift_fbits((lift_f32(v[0]) + lift_f32(v[24])));
  v[0] = lift_fbits((lift_f32(v[12]) * lift_f32(v[10])));
  v[6] = lift_fbits((lift_f32(v[14]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[13]) * lift_f32(v[29])));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (138))), 2); v[3] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[29] & 0xffffffffULL)); memcpy((void *)((sp + (68))), &t, 4); }
  v[29] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); v[1] = (u128)t; }
  v[8] = (u128)(uint64_t)((uint32_t)x[27]);
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[14] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[12]) * lift_f32(v[5])));
  v[12] = lift_fbits((lift_f32(v[13]) * lift_f32(v[15])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[12] = lift_fbits((lift_f32(v[19]) * lift_f32(v[1])));
  v[19] = lift_fbits((lift_f32(v[19]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[12])));
  v[12] = lift_fbits((lift_f32(v[21]) * lift_f32(v[1])));
  v[21] = lift_fbits((lift_f32(v[21]) * lift_f32(v[0])));
  v[19] = lift_fbits((lift_f32(v[23]) + lift_f32(v[19])));
  v[23] = lift_fbits((lift_f32(v[11]) * lift_f32(v[1])));
  v[11] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[24] = lift_fbits((lift_f32(v[24]) + lift_f32(v[12])));
  v[6] = lift_fbits((lift_f32(v[6]) + lift_f32(v[21])));
  v[21] = lift_fbits((lift_f32(v[29]) + lift_f32(v[23])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[11])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[20])));
  v[19] = lift_fbits((lift_f32(v[19]) * lift_f32(v[20])));
  v[20] = lift_fbits((lift_f32(v[24]) * lift_f32(v[22])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[22])));
  v[21] = lift_fbits((lift_f32(v[21]) * lift_f32(v[8])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[8])));
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (100))) + 0), 4); v[8] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (100))) + 4), 4); v[22] = (u128)t; }
  v[19] = lift_fbits((lift_f32(v[19]) + lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[14])));
  v[20] = lift_fbits((lift_f32(v[20]) + lift_f32(v[14])));
  v[19] = lift_fbits((lift_f32(v[19]) * lift_f32(v[22])));
  v[19] = lift_fbits((lift_f32(v[19]) / lift_f32(v[26])));
  v[24] = lift_fbits((lift_f32(v[19]) + lift_f32(v[8])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); v[19] = (u128)t; }
  v[6] = lift_fbits((lift_f32(v[6]) + lift_f32(v[4])));
  v[21] = lift_fbits((lift_f32(v[21]) + lift_f32(v[14])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[22])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[22])));
  v[20] = lift_fbits((lift_f32(v[20]) * lift_f32(v[22])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[22])));
  v[21] = lift_fbits((lift_f32(v[21]) * lift_f32(v[22])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[26])));
  v[6] = lift_fbits((lift_f32(v[6]) / lift_f32(v[28])));
  v[20] = lift_fbits((lift_f32(v[20]) / lift_f32(v[28])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[9])));
  v[29] = lift_fbits((lift_f32(v[21]) / lift_f32(v[9])));
  v[22] = v[9];
  v[23] = lift_fbits((lift_f32(v[2]) + lift_f32(v[19])));
  v[21] = lift_fbits((lift_f32(v[6]) + lift_f32(v[8])));
  v[9] = lift_fbits((lift_f32(v[20]) + lift_f32(v[19])));
  v[20] = lift_fbits((lift_f32(v[3]) + lift_f32(v[8])));
  v[19] = lift_fbits((lift_f32(v[29]) + lift_f32(v[19])));
  v[2] = lift_fbits((lift_f32(v[21]) - lift_f32(v[24])));
  v[3] = lift_fbits((lift_f32(v[9]) - lift_f32(v[23])));
  v[6] = lift_fbits((lift_f32(v[20]) - lift_f32(v[24])));
  v[29] = lift_fbits((lift_f32(v[19]) - lift_f32(v[23])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[29])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[6])));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_4d68f0;
  x[4] = x[0] + (x[4] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4]) + 0), 4); v[13] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4]) + 4), 4); v[12] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (8))), 4); v[11] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 4), 4); v[8] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[13]) * lift_f32(v[27])));
  v[3] = lift_fbits((lift_f32(v[12]) * lift_f32(v[30])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[3] = lift_fbits((lift_f32(v[11]) * lift_f32(v[31])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[3] = (u128)(uint64_t)((uint32_t)x[27]);
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[3])));
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (108))) + 0), 4); v[29] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (108))) + 4), 4); v[3] = (u128)t; }
  v[30] = lift_fbits((lift_f32(v[2]) + lift_f32(v[25])));
  { double a = lift_f32(v[30]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d658c;
  v[2] = lift_fbits((lift_f32(v[13]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[12]) * lift_f32(v[15])));
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); v[2] = (u128)t; }
  v[27] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[27])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[30])));
  { double a = lift_f32(v[24]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[25] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  if (!fn) goto L_4d6904;
  { double a = lift_f32(v[21]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d6904;
  { double a = lift_f32(v[20]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d6904;
  { double a = lift_f32(v[25]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d6904;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
  goto L_4d68fc;
L_4d68f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 4), 4); v[8] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); v[29] = (u128)t; }
L_4d68fc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); v[3] = (u128)t; }
  goto L_4d6590;
L_4d6904:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[24]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d6938;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[21]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d6938;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[20]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d6938;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[25]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4d68fc;
L_4d6938:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[13]) * lift_f32(v[10])));
  v[1] = lift_fbits((lift_f32(v[11]) * lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); v[3] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[12]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[27])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[14])));
  { double a = lift_f32(v[23]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[30])));
  v[27] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  if (!fn) goto L_4d6990;
  { double a = lift_f32(v[9]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d6990;
  { double a = lift_f32(v[19]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d6990;
  { double a = lift_f32(v[27]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d6590;
L_4d6990:;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[23]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d69c0;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d69c0;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[19]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d69c0;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[27]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4d6590;
L_4d69c0:;
  v[0] = lift_fbits((lift_f32(v[26]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[28]) - lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[22]) - lift_f32(v[3])));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[30]) - lift_f32(v[3])));
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  x[4] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[4]);
  x[7] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[4] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[6]);
  x[4] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[7]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x160ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4d68fc;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); v[0] = (u128)t; }
  { double a = lift_f32(v[17]), b = lift_f32(v[18]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits((fn) ? lift_f32(v[18]) : lift_f32(v[17]));
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (28))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[5]));
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[16])));
  { double a = lift_f32(v[16]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); v[0] = (u128)t; }
  x[5] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[5]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[5]));
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[7])));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (48))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); v[0] = (u128)t; }
  { double a = lift_f32(v[7]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[5] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[5]));
  x[6] = (uint32_t)((uint32_t)x[4] >> 4);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (52))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((0x6ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(0x5ffULL);
  x[4] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[6]));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (68))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (72))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (88))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (92))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 2); x[7] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 2); x[7] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (16))), &t, 4); }
  if ((fn != fv)) goto L_4d6cd8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[3]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[13] = (uint64_t)t; }
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[7] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  x[19] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[6]);
  x[6] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[6]);
  x[19] = (uint32_t)((uint32_t)x[19] >> 16);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[5] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (128))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (129))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (130))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[0] = (u128)t; }
  x[28] = (uint32_t)(0x80ULL);
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0xffff0000ULL) | 0x80000ULL);
  x[12] = (uint32_t)((uint32_t)x[30]);
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[7] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[6]);
  x[19] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[6]);
  x[6] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  x[19] = (uint32_t)((uint32_t)x[19] >> 16);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (140))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (141))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (142))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); v[0] = (u128)t; }
  x[6] = (uint32_t)(0x601ULL);
  x[4] = x[6] - x[4];
  x[4] = x[5] + (x[4] << 3);
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[6] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[5]);
  x[7] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[5]);
  x[5] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (152))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (153))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (154))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); v[0] = (u128)t; }
  x[5] = (uint32_t)(0x7aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (131))), &t, 1); }
  x[7] = (uint32_t)((uint32_t)x[14]);
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[6] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[5]);
  x[7] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[5]);
  x[5] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[5]);
  x[14] = (uint32_t)(0xffULL);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (155))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (143))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[24] & 0xffffffffULL)); memcpy((void *)(((x[8] + (132))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (132))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (144))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)(((x[8] + (144))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (156))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (156))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[25] & 0xffffffffULL)); memcpy((void *)(((x[8] + (168))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[27] & 0xffffffffULL)); memcpy((void *)(((x[8] + (168))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (164))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (165))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (166))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (x[28] << 0))), 8); x[5] = (uint64_t)t; }
  x[6] = x[8];
  x[13] = (uint32_t)(0x1000ULL);
  x[7] = x[5] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)(x[6] + (120)), &t, 8); }
  x[6] = x[6] + (120);
  x[6] = (x[6] & ~0x3ULL) | ((x[5] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[4] + (x[28] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[3]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (17))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (18))), 1); x[6] = (uint64_t)t; }
  x[7] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[7] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[7]);
  x[19] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[3]);
  x[19] = (uint32_t)((uint32_t)x[19] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (8))), &t, 1); }
  x[19] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[5]);
  x[7] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[6]);
  x[19] = (uint32_t)((uint32_t)x[19] >> 12);
  x[7] = (uint32_t)((uint32_t)x[7] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (10))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[0] = (u128)t; }
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[2]);
  x[7] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[3]);
  x[19] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 12);
  x[19] = (uint32_t)((uint32_t)x[19] >> 12);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (36))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (37))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (38))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[1] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[3]);
  x[7] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[6]);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  x[7] = (uint32_t)((uint32_t)x[7] >> 12);
  x[1] = (uint32_t)((uint32_t)x[1] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (56))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (57))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (58))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); v[0] = (u128)t; }
  x[17] = (uint32_t)(0x7cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[17] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[17]);
  x[1] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[3]);
  x[2] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[5]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[6]);
  x[1] = (uint32_t)((uint32_t)x[1] >> 12);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  x[17] = (uint32_t)((uint32_t)x[17] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (39))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (96))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (104))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[24] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[25] & 0xffffffffULL)); memcpy((void *)(((x[8] + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[27] & 0xffffffffULL)); memcpy((void *)(((x[8] + (80))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (76))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (77))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (78))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (x[28] << 0))), 8); x[17] = (uint64_t)t; }
  x[1] = x[8] + (176);
  x[2] = x[17] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[4] + (x[28] << 0))), &t, 8); }
  x[8] = x[1];
  goto L_4d68fc;
L_4d6cd8:;
  { uint32_t t = (uint32_t)((uint64_t)(v[24] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[25] & 0xffffffffULL)); memcpy((void *)(((x[8] + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[27] & 0xffffffffULL)); memcpy((void *)(((x[8] + (80))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 4); x[17] = (uint64_t)t; }
  x[12] = (uint32_t)(0x7cULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (96))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (76))), &t, 4); }
  x[17] = (uint32_t)(0xffULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (104))) + 8), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (39))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[17] = (uint64_t)t; }
  x[1] = (uint32_t)(0x601ULL);
  x[1] = x[1] - x[4];
  x[12] = (uint32_t)(0x80ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[17]), 8); x[17] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x80000ULL);
  x[17] = x[17] + (x[1] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (x[12] << 0))), 8); x[1] = (uint64_t)t; }
  x[2] = x[1] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[8]), &t, 8); }
  x[2] = x[8] + (120);
  x[8] = (x[8] & ~0x3ULL) | ((x[1] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[17] + (x[12] << 0))), &t, 8); }
  x[8] = x[2];
  goto L_4d68fc;
L_4d6d58:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
L_4d6d5c:;
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[15] + (28);
  if ((fz || fn != fv)) goto L_4d5788;
L_4d6d6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (14))), 1); x[4] = (uint64_t)t; }
  x[7] = x[0] + (x[17] << 4);
  x[3] = x[7];
  x[2] = x[0] + (x[6] << 4);
  x[1] = x[0] + (x[5] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[3] + (12)), 4); v[17] = (u128)t; }
  x[3] = x[3] + (12);
  x[17] = x[0] + (x[4] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2] + (12)), 4); v[18] = (u128)t; }
  x[2] = x[2] + (12);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1] + (12)), 4); v[16] = (u128)t; }
  x[1] = x[1] + (12);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17] + (12)), 4); v[7] = (u128)t; }
  x[17] = x[17] + (12);
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[17]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d6dd0;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[18]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d6dd0;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[16]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d6dd0;
  v[0] = (u128)(uint64_t)((uint32_t)x[23]);
  { double a = lift_f32(v[7]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d6d5c;
L_4d6dd0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (140))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (142))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (144))), 2); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[7]) + 0), 4); v[23] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[7]) + 4), 4); v[24] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[7] + (8))), 4); v[19] = (u128)t; }
  v[25] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[26] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[30] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[31] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[23]) * lift_f32(v[26])));
  v[1] = lift_fbits((lift_f32(v[24]) * lift_f32(v[30])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); v[3] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[19]) * lift_f32(v[31])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[27] = lift_fbits((lift_f32(v[0]) + lift_f32(v[25])));
  { double a = lift_f32(v[27]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d6d5c;
  x[6] = x[0] + (x[6] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[6]) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[6]) + 4), 4); v[14] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[6] + (8))), 4); v[21] = (u128)t; }
  v[20] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((lift_f32(v[1]) * lift_f32(v[26])));
  v[2] = lift_fbits((lift_f32(v[14]) * lift_f32(v[30])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[21]) * lift_f32(v[31])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[20])));
  v[28] = lift_fbits((lift_f32(v[0]) + lift_f32(v[25])));
  { double a = lift_f32(v[28]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d6d5c;
  x[5] = x[0] + (x[5] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5]) + 0), 4); v[12] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5]) + 4), 4); v[13] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); v[11] = (u128)t; }
  v[22] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((lift_f32(v[12]) * lift_f32(v[26])));
  v[2] = lift_fbits((lift_f32(v[13]) * lift_f32(v[30])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[11]) * lift_f32(v[31])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[22])));
  v[10] = lift_fbits((lift_f32(v[0]) + lift_f32(v[25])));
  { double a = lift_f32(v[10]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d6d5c;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (130))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (134))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (136))), 2); v[8] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (148))) + 4), 4); v[6] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[9] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[8] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[8] = r; }
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[15] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[9] = lift_fbits((float)((int32_t)(uint64_t)(v[9] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[8] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[23]) * lift_f32(v[9])));
  v[4] = lift_fbits((lift_f32(v[24]) * lift_f32(v[2])));
  v[23] = lift_fbits((lift_f32(v[23]) * lift_f32(v[5])));
  v[24] = lift_fbits((lift_f32(v[24]) * lift_f32(v[15])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[1]) * lift_f32(v[9])));
  v[23] = lift_fbits((lift_f32(v[23]) + lift_f32(v[24])));
  v[24] = lift_fbits((lift_f32(v[14]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[5])));
  v[8] = lift_fbits((lift_f32(v[14]) * lift_f32(v[15])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (80))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (132))), 2); v[0] = (u128)t; }
  v[24] = lift_fbits((lift_f32(v[4]) + lift_f32(v[24])));
  v[4] = lift_fbits((lift_f32(v[12]) * lift_f32(v[9])));
  v[8] = lift_fbits((lift_f32(v[1]) + lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[13]) * lift_f32(v[2])));
  v[29] = lift_fbits((lift_f32(v[4]) + lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (72))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (138))), 2); v[0] = (u128)t; }
  v[14] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[6] = r; }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (68))), &t, 4); }
  v[2] = (u128)(uint64_t)((uint32_t)x[27]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[6] = lift_fbits((lift_f32(v[12]) * lift_f32(v[5])));
  v[12] = lift_fbits((lift_f32(v[13]) * lift_f32(v[15])));
  v[6] = lift_fbits((lift_f32(v[6]) + lift_f32(v[12])));
  v[12] = lift_fbits((lift_f32(v[19]) * lift_f32(v[1])));
  v[19] = lift_fbits((lift_f32(v[19]) * lift_f32(v[0])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[12])));
  v[12] = lift_fbits((lift_f32(v[21]) * lift_f32(v[1])));
  v[21] = lift_fbits((lift_f32(v[21]) * lift_f32(v[0])));
  v[19] = lift_fbits((lift_f32(v[23]) + lift_f32(v[19])));
  v[23] = lift_fbits((lift_f32(v[11]) * lift_f32(v[1])));
  v[11] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[24] = lift_fbits((lift_f32(v[24]) + lift_f32(v[12])));
  v[21] = lift_fbits((lift_f32(v[8]) + lift_f32(v[21])));
  v[23] = lift_fbits((lift_f32(v[29]) + lift_f32(v[23])));
  v[6] = lift_fbits((lift_f32(v[6]) + lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[20])));
  v[19] = lift_fbits((lift_f32(v[19]) * lift_f32(v[20])));
  v[20] = lift_fbits((lift_f32(v[24]) * lift_f32(v[22])));
  v[21] = lift_fbits((lift_f32(v[21]) * lift_f32(v[22])));
  v[22] = lift_fbits((lift_f32(v[23]) * lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[6]) * lift_f32(v[2])));
  v[6] = lift_fbits((lift_f32(v[19]) + lift_f32(v[4])));
  v[19] = lift_fbits((lift_f32(v[20]) + lift_f32(v[14])));
  v[20] = lift_fbits((lift_f32(v[21]) + lift_f32(v[4])));
  v[21] = lift_fbits((lift_f32(v[22]) + lift_f32(v[14])));
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (100))) + 0), 4); v[8] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (100))) + 4), 4); v[22] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[14])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[22])));
  v[6] = lift_fbits((lift_f32(v[6]) / lift_f32(v[27])));
  v[24] = lift_fbits((lift_f32(v[6]) + lift_f32(v[8])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); v[6] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[22])));
  v[20] = lift_fbits((lift_f32(v[20]) * lift_f32(v[22])));
  v[19] = lift_fbits((lift_f32(v[19]) * lift_f32(v[22])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[22])));
  v[21] = lift_fbits((lift_f32(v[21]) * lift_f32(v[22])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[27])));
  v[20] = lift_fbits((lift_f32(v[20]) / lift_f32(v[28])));
  v[19] = lift_fbits((lift_f32(v[19]) / lift_f32(v[28])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[10])));
  v[29] = lift_fbits((lift_f32(v[21]) / lift_f32(v[10])));
  v[22] = v[10];
  v[23] = lift_fbits((lift_f32(v[3]) + lift_f32(v[6])));
  v[21] = lift_fbits((lift_f32(v[20]) + lift_f32(v[8])));
  v[19] = lift_fbits((lift_f32(v[19]) + lift_f32(v[6])));
  v[20] = lift_fbits((lift_f32(v[2]) + lift_f32(v[8])));
  v[10] = lift_fbits((lift_f32(v[29]) + lift_f32(v[6])));
  v[2] = lift_fbits((lift_f32(v[21]) - lift_f32(v[24])));
  v[3] = lift_fbits((lift_f32(v[19]) - lift_f32(v[23])));
  v[6] = lift_fbits((lift_f32(v[20]) - lift_f32(v[24])));
  v[29] = lift_fbits((lift_f32(v[10]) - lift_f32(v[23])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[29])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[6])));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_4d70bc;
  x[4] = x[0] + (x[4] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4]) + 0), 4); v[13] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4]) + 4), 4); v[12] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (8))), 4); v[11] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 4), 4); v[8] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[13]) * lift_f32(v[26])));
  v[3] = lift_fbits((lift_f32(v[12]) * lift_f32(v[30])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[3] = lift_fbits((lift_f32(v[11]) * lift_f32(v[31])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[3] = (u128)(uint64_t)((uint32_t)x[27]);
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[3])));
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (108))) + 0), 4); v[29] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (108))) + 4), 4); v[3] = (u128)t; }
  v[30] = lift_fbits((lift_f32(v[2]) + lift_f32(v[25])));
  { double a = lift_f32(v[30]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_4d6d58;
  v[2] = lift_fbits((lift_f32(v[13]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[12]) * lift_f32(v[15])));
  v[0] = lift_fbits((lift_f32(v[11]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); v[2] = (u128)t; }
  v[26] = (u128)(uint64_t)((uint32_t)x[27]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[26])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[30])));
  { double a = lift_f32(v[24]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[25] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  if (!fn) goto L_4d70d0;
  { double a = lift_f32(v[21]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d70d0;
  { double a = lift_f32(v[20]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d70d0;
  { double a = lift_f32(v[25]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d70d0;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
  goto L_4d70c8;
L_4d70bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 0), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (84))) + 4), 4); v[8] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); v[29] = (u128)t; }
L_4d70c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); v[3] = (u128)t; }
  goto L_4d6d5c;
L_4d70d0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); v[15] = (u128)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[24]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d7104;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[21]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d7104;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[20]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d7104;
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  { double a = lift_f32(v[25]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4d70c8;
L_4d7104:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[13]) * lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[11]) * lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); v[3] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[12]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[26])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[14])));
  { double a = lift_f32(v[23]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[30])));
  v[26] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  if (!fn) goto L_4d715c;
  { double a = lift_f32(v[19]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d715c;
  { double a = lift_f32(v[10]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4d715c;
  { double a = lift_f32(v[26]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4d6d5c;
L_4d715c:;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[23]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d718c;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[19]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d718c;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[10]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4d718c;
  v[0] = (u128)(uint64_t)((uint32_t)x[24]);
  { double a = lift_f32(v[26]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4d6d5c;
L_4d718c:;
  v[0] = lift_fbits((lift_f32(v[27]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[28]) - lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[22]) - lift_f32(v[3])));
  x[4] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[30]) - lift_f32(v[3])));
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  x[4] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[4]);
  x[7] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[4] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[6]);
  x[4] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[7]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x160ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4d70c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (-13))), 1); v[0] = (u128)t; }
  { double a = lift_f32(v[17]), b = lift_f32(v[18]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits((fn) ? lift_f32(v[18]) : lift_f32(v[17]));
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (28))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (-12))), 1); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[5]));
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[16])));
  { double a = lift_f32(v[16]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (-9))), 1); v[0] = (u128)t; }
  x[5] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[5]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[5]));
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[7])));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (48))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (-8))), 1); v[0] = (u128)t; }
  { double a = lift_f32(v[7]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[5] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[5]));
  x[6] = (uint32_t)((uint32_t)x[4] >> 4);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (52))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (-5))), 1); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((0x6ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(0x5ffULL);
  x[4] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[6]));
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (68))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (-4))), 1); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (72))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (-3))), 1); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (88))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (-2))), 1); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (92))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (-11))), 2); x[7] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (-7))), 2); x[7] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (16))), &t, 4); }
  if ((fn != fv)) goto L_4d74c4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[3]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[5] = (uint64_t)t; }
  x[14] = (uint32_t)(0xffULL);
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[7] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[5] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (128))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[12] = (uint64_t)t; }
  x[28] = (uint32_t)(0x80ULL);
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0xffff0000ULL) | 0x80000ULL);
  x[19] = (uint32_t)((uint32_t)x[30]);
  x[7] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[6]);
  x[6] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (129))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (130))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[0] = (u128)t; }
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[7] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (140))), &t, 1); }
  x[7] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[6]);
  x[6] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (141))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (142))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); v[0] = (u128)t; }
  x[6] = (uint32_t)(0x601ULL);
  x[4] = x[6] - x[4];
  x[4] = x[5] + (x[4] << 3);
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[6] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[5]);
  x[7] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[5]);
  x[5] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (152))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (153))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (154))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); v[0] = (u128)t; }
  x[5] = (uint32_t)(0x7aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (131))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (155))), &t, 1); }
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[6] = (uint32_t)((uint32_t)x[30] * (uint32_t)x[5]);
  x[7] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[5]);
  x[5] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[6] >> 16);
  x[7] = (uint32_t)((uint32_t)x[7] >> 16);
  x[5] = (uint32_t)((uint32_t)x[5] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (143))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[24] & 0xffffffffULL)); memcpy((void *)(((x[8] + (132))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (132))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (144))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (144))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (156))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)(((x[8] + (156))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[25] & 0xffffffffULL)); memcpy((void *)(((x[8] + (168))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[26] & 0xffffffffULL)); memcpy((void *)(((x[8] + (168))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (164))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[8] + (165))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (166))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (x[28] << 0))), 8); x[5] = (uint64_t)t; }
  x[6] = x[8];
  x[12] = (uint32_t)(0x1000ULL);
  x[13] = (uint32_t)(0x7cULL);
  x[7] = x[5] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)(x[6] + (120)), &t, 8); }
  x[6] = x[6] + (120);
  x[6] = (x[6] & ~0x3ULL) | ((x[5] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[4] + (x[28] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[3]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (-1))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[6] = (uint64_t)t; }
  x[7] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[7] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[7]);
  x[3] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[3]);
  x[5] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[5]);
  x[6] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[6]);
  x[3] = (uint32_t)((uint32_t)x[3] >> 12);
  x[5] = (uint32_t)((uint32_t)x[5] >> 12);
  x[6] = (uint32_t)((uint32_t)x[6] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[8] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[8] + (10))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[5] = (uint64_t)t; }
  x[6] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[6] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[6]);
  x[2] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[2]);
  x[3] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[3]);
  x[5] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  x[3] = (uint32_t)((uint32_t)x[3] >> 12);
  x[5] = (uint32_t)((uint32_t)x[5] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (36))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[8] + (37))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (38))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[3] = (uint64_t)t; }
  x[5] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[5] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[2]);
  x[3] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[3]);
  x[1] = (uint32_t)((uint32_t)x[1] >> 12);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  x[3] = (uint32_t)((uint32_t)x[3] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (56))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (57))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[8] + (58))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (13))), 1); x[3] = (uint64_t)t; }
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[17] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[17]);
  x[1] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[2]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[3]);
  x[1] = (uint32_t)((uint32_t)x[1] >> 12);
  x[2] = (uint32_t)((uint32_t)x[2] >> 12);
  x[17] = (uint32_t)((uint32_t)x[17] >> 12);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (39))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (96))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (104))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[24] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[25] & 0xffffffffULL)); memcpy((void *)(((x[8] + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[26] & 0xffffffffULL)); memcpy((void *)(((x[8] + (80))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (76))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (77))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (78))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (x[28] << 0))), 8); x[17] = (uint64_t)t; }
  x[1] = x[8] + (176);
  x[2] = x[17] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[4] + (x[28] << 0))), &t, 8); }
  x[8] = x[1];
  goto L_4d70c8;
L_4d74c4:;
  { uint32_t t = (uint32_t)((uint64_t)(v[24] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[23] & 0xffffffffULL)); memcpy((void *)(((x[8] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[21] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[19] & 0xffffffffULL)); memcpy((void *)(((x[8] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[20] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)(((x[8] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[25] & 0xffffffffULL)); memcpy((void *)(((x[8] + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[26] & 0xffffffffULL)); memcpy((void *)(((x[8] + (80))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (-1))), 4); x[17] = (uint64_t)t; }
  x[12] = (uint32_t)(0x7cULL);
  x[1] = (uint32_t)(0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (56))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 4); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (39))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (96))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[8] + (104))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (76))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[17] = (uint64_t)t; }
  x[1] = (uint32_t)(0x601ULL);
  x[1] = x[1] - x[4];
  x[12] = (uint32_t)(0x80ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[17]), 8); x[17] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x80000ULL);
  x[17] = x[17] + (x[1] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (x[12] << 0))), 8); x[1] = (uint64_t)t; }
  x[2] = x[1] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[8]), &t, 8); }
  x[2] = x[8] + (120);
  x[8] = (x[8] & ~0x3ULL) | ((x[1] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[17] + (x[12] << 0))), &t, 8); }
  x[8] = x[2];
  goto L_4d70c8;
L_4d7550:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[20] = (uint64_t)t; }
  goto L_4d55f4;
L_4d7560:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
L_4d7568:;
  x[8] = (uint32_t)(0x40b8ULL);
  x[20] = x[15] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  if ((!fz && fn == fv)) goto L_4d762c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0138UL)), 8); x[8] = (uint64_t)t; }
  x[22] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[23] = (uint64_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[10] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)(0x1f0ULL);
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[19] = x[8] + x[9];
  x[8] = (uint32_t)((uint32_t)x[10] + (497));
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb09612UL)), &t, 2); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0xb09610UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dba84UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawMoveEP7DR_MOVEP8PS1_RECTii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x80000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[19];
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x7ULL);
  x[8] = x[19] - x[8];
  x[8] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8] + 1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1))), &t, 1); }
L_4d762c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4d766c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); v[14] = (u128)t; }
  sp = sp + (336);
  return lift_x01{x[0], x[1]};
L_4d766c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4d54a4(0x4d54a4UL, (void *)&asm_4d54a4);
