#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp17CampCharacterDrawEv @ 0x42a2f8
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

static lift_x01 asm_42a2f8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-208);
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_42aacc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902a68UL)), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902a70UL)), 8); v[10] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  x[25] = (uint32_t)(0ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[8] = lift_vsplat(e, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  if ((uint32_t)x[8] != 0) goto L_42a46c;
  goto L_42a454;
L_42a368:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (11))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (10))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (11))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[1] = (u128)t; }
  x[13] = (uint32_t)(0xa00ULL);
  x[14] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[10] = x[20] << 3;
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[9] = (uint64_t)t; }
  x[12] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[13];
  x[15] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[9] = (uint64_t)t; }
  x[8] = x[15] + x[8] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9];
  x[12] = (x[12] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  x[11] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 8); }
  x[12] = (uint32_t)(0x7f40ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[14]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (18))), &t, 2); }
  x[12] = (uint32_t)(0x5eULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (26))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (48))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); v[10] = (u128)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); v[8] = (u128)t; }
  x[9] = x[9] + (96);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[14]), &t, 8); }
  x[11] = (x[11] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 8); }
L_42a454:;
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[19] + (280);
  if (fz) goto L_42aacc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_42a454;
L_42a46c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_42a484;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_42a454;
L_42a484:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_42a454;
  x[8] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (208)), 8); x[21] = (uint64_t)t; }
  x[8] = x[8] + (208);
  x[12] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-10))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-56))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-40))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (51))), 1); x[28] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[1], 2);
  x[10] = x[10] + (x[9] << 2);
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  v[0] = lift_vf(1, v[0], v[8], 2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-11))), 1); x[8] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[11]);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[1] = lift_vf1(0, v[1], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  v[0] = lift_vf1(2, v[0], 2);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  v[0] = lift_vi(0, v[0], v[9], 32, 2);
  x[12] = (x[12] & ~0x7f8ULL) | ((x[9] << 3) & 0x7f8ULL);
  v[0] = lift_vi(4, v[10], v[0], 32, 2);
  x[20] = x[12] + x[8];
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_42a5c8;
  x[8] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_42a5c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[27] = (uint64_t)t; }
  if ((uint32_t)x[27] == 0) goto L_42a5c8;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (32))), 16); v[0] = (u128)t; }
  x[22] = x[21] + (16);
  x[23] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[24] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
L_42a51c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x30ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_42a55c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42a55c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (5))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42a55c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_42a55c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_42a59c;
L_42a55c:;
  x[0] = x[19];
  x[1] = x[21];
  x[2] = x[22];
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x42aafcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp19CSetCharPrimPolyFT4EP8CHARDATAP20MOTIONANIME_HEADDATAP14MOTION_TEXDATAiii
L_42a578:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[8] = (uint64_t)t; }
  x[9] = x[22] + (16);
  x[27] = (uint32_t)((uint32_t)x[27] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x40ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[22] : (uint64_t)(x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[8] + (14);
  if ((!fz && fn == fv)) goto L_42a51c;
  goto L_42a5c8;
L_42a59c:;
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_42a55c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (164))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_42a55c;
  x[0] = x[19];
  x[2] = x[22];
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x42b5a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp16CSetCharPrimSprtEP8CHARDATAP20MOTIONANIME_HEADDATAP14MOTION_TEXDATAiii
  goto L_42a578;
L_42a5c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_42a6d0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 12) & 1) != 0) goto L_42a6d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (261))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (263))), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (261))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_42a5f4;
  x[10] = (uint32_t)(((uint32_t)x[11]) ? ((uint32_t)x[10] / (uint32_t)x[11]) : 0);
L_42a5f4:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_42a6d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (260))), 1); x[10] = (uint64_t)t; }
  x[9] = x[26] + (x[28] << 3);
  x[11] = x[9] + (8);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (261))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (260))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_42a69c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_42a644;
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_42a654;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1000ULL);
  x[9] = (uint32_t)((uint32_t)x[10]);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (260))), &t, 1); }
  goto L_42a698;
L_42a644:;
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_42a668;
  x[9] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (260))), &t, 1); }
  goto L_42a69c;
L_42a654:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (260))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (7))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (259))), &t, 1); }
  goto L_42a69c;
L_42a668:;
  if ((((uint32_t)x[8] >> 29) & 1) != 0) goto L_42a688;
  x[9] = (uint32_t)((uint32_t)x[10] + (-1));
  x[10] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xfdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20000000ULL);
  x[9] = (uint32_t)(((fc && !fz)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (260))), &t, 1); }
  goto L_42a698;
L_42a688:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xdfffffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8000000ULL);
  x[9] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (260))), &t, 1); }
L_42a698:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (244))), &t, 4); }
L_42a69c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = x[8] + (x[10] << 3);
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[10] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + x[10];
  if (fz) goto L_42a6cc;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
L_42a6bc:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[8] = x[8] + x[10];
  if (!fz) goto L_42a6bc;
L_42a6cc:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (208))), &t, 8); }
L_42a6d0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42a454;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (32))), 16); v[2] = (u128)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL));
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)(0x46000000ULL);
  v[9] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x42000000ULL);
  v[1] = lift_fbits((lift_f32(v[9]) / lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (28))), &t, 4); }
  v[0] = lift_fbits((!fz) ? lift_f32(v[1]) : lift_f32(v[0]));
  v[0] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[22] = (uint64_t)t; }
  x[21] = x[0];
  x[9] = (uint32_t)((uint32_t)(v[2] >> (32 * 1)));
  v[10] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(((uint32_t)x[8] & 0x7fULL) << 5);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (164))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x43800000ULL);
  v[12] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x44c00000ULL);
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[13] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((!fz) ? lift_f32(v[0]) : lift_f32(v[12]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  x[8] = (uint32_t)(0x39800000ULL);
  v[2] = lift_fbits((lift_f32(v[13]) / lift_f32(v[0])));
  v[14] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x46400000ULL);
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  v[15] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[14])));
  v[0] = lift_fbits((lift_f32(v[15]) / lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x45000000ULL);
  v[11] = v[10];
  v[10] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((!fz) ? lift_f32(v[0]) : lift_f32(v[12]));
  v[1] = lift_fbits((lift_f32(v[9]) / lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[8]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[10]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(((uint32_t)x[8] & 0x7fULL) << 5);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (164))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)((sp + (32))), &t, 4); }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((!fz) ? lift_f32(v[0]) : lift_f32(v[12]));
  v[2] = lift_fbits((lift_f32(v[13]) / lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[14])));
  v[0] = lift_fbits((lift_f32(v[15]) / lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[11])));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[9]) / lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((!fz) ? lift_f32(v[1]) : lift_f32(v[0]));
  v[0] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(((uint32_t)x[8] & 0x7fULL) << 5);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (164))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  x[8] = (uint32_t)(0x46200000ULL);
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((!fz) ? lift_f32(v[0]) : lift_f32(v[12]));
  v[2] = lift_fbits((lift_f32(v[13]) / lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[14])));
  v[2] = lift_fbits((lift_f32(v[15]) / lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[11])));
  v[11] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[11]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((!fz) ? lift_f32(v[0]) : lift_f32(v[12]));
  v[1] = lift_fbits((lift_f32(v[9]) / lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[8]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[10]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(((uint32_t)x[8] & 0x7fULL) << 5);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (164))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  x[8] = (uint32_t)(0x8078ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x7f860000ULL);
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits((!fz) ? lift_f32(v[1]) : lift_f32(v[12]));
  v[2] = lift_fbits((lift_f32(v[13]) / lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[2]) * lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[14])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  x[8] = (uint32_t)(0x8080ULL);
  v[3] = lift_fbits((lift_f32(v[15]) / lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3e0000ULL);
  v[1] = lift_fbits((lift_f32(v[11]) / lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (24))), &t, 4); }
  x[8] = (uint32_t)(0xa878ULL);
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (38))), &t, 2); }
  x[8] = (uint32_t)(0xa880ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (40))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11c8UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_42a368;
  x[8] = (uint32_t)(0x8080ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (10))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[1] = (u128)t; }
  x[13] = (uint32_t)(0xa00ULL);
  x[14] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[11] = x[20] << 3;
  x[2] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[9] = (uint64_t)t; }
  x[12] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); v[10] = (u128)t; }
  x[8] = x[10] + x[8] * x[13];
  x[15] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); v[8] = (u128)t; }
  x[12] = x[15] + x[10] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 0))), 8); x[9] = (uint64_t)t; }
  x[13] = x[8];
  x[13] = (x[13] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  x[9] = x[8] + (48);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[12] + (x[11] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_42a454;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (11))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x7fc0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (18))), &t, 2); }
  x[12] = (uint32_t)(0x1eULL);
  x[11] = (uint32_t)((uint32_t)x[11] | 0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (26))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (11))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 2); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11c8UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (36))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (22))), 2); x[17] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[11] + (-128));
  x[1] = (uint32_t)((uint32_t)x[11] + (-121));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[0]));
  x[11] = (uint32_t)((uint32_t)x[11] + (-113));
  x[1] = (uint32_t)((uint32_t)x[1] >> 3);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[0]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (30))), 2); x[0] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[1]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[1]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[1]);
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[1]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (38))), 2); x[1] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 4);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[11]);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[11]);
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (38))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[1] = (u128)t; }
  x[10] = x[12] + x[10] * x[2];
  x[10] = x[10] + ((uint64_t)(uint32_t)(uint32_t)x[20] << 3);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (-8))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[12] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (-8))), 8); x[11] = (uint64_t)t; }
  x[8] = x[8] + (96);
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (-8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  goto L_42a454;
L_42aacc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[14] = (u128)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_42a2f8(0x42a2f8UL, (void *)&asm_42a2f8);
