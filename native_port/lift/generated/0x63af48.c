#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14Camera_Controlv @ 0x53af48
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

static lift_x01 asm_53af48(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp + (-64)), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b30ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_53aff4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a0fULL);
  x[9] = x[8] + x[9];
  if ((uint32_t)x[10] == 0) goto L_53afbc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (296))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53afd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6816))), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xaULL);
  x[12] = (uint32_t)(0x6ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10] * (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  goto L_53afdc;
L_53afbc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53aff4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (280))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53b008;
  x[8] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (280))), &t, 1); }
  goto L_53aff4;
L_53afd8:;
  x[9] = (uint32_t)((uint32_t)x[9] + (20));
L_53afdc:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6728))), &t, 2); }
  x[9] = (uint32_t)(0x1a4aULL);
  x[10] = (uint32_t)(0xa00000ULL);
  x[11] = (uint32_t)(0x424ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6736))), &t, 4); }
L_53aff4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_53b008:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6926))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53b054;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6926))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6928))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53b068;
L_53b020:;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6928))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (25))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53b07c;
L_53b030:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6688))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_53b180;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (254))), 2); x[21] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (6740))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (256))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6742))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (258))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (6744))), &t, 2); }
  goto L_53b1c0;
L_53b054:;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (6768))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (6752))), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6928))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53b020;
L_53b068:;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (6800))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (6784))), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (25))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53b030;
L_53b07c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (41))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6752))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_53b1c8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (254))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (258))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (256))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  v[0] = (u128)(uint64_t)((uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  v[0] = lift_vshift(v[0], 0, 32, 2, 16);  // shl
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  v[0] = lift_vshift(v[0], 2, 32, 2, 16);  // sshr
  x[13] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6760))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_53b0fc;
L_53b0c4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (254))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (258))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (256))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  v[1] = (u128)(uint64_t)((uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  v[1] = lift_vshift(v[1], 0, 32, 2, 16);  // shl
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  { u128 a_ = v[1], d_ = v[0], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (uint64_t)((int64_t)(int32_t)e >> 16); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[0] = r_; }  // ssra
L_53b0fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6768))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_53b13c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (254))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (258))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (256))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  v[1] = (u128)(uint64_t)((uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  v[1] = lift_vshift(v[1], 0, 32, 2, 16);  // shl
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  { u128 a_ = v[1], d_ = v[0], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (uint64_t)((int64_t)(int32_t)e >> 16); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[0] = r_; }  // ssra
L_53b13c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6776))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_53b1e0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (254))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (258))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (256))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  v[1] = (u128)(uint64_t)((uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  v[1] = lift_vshift(v[1], 0, 32, 2, 16);  // shl
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  { u128 a_ = v[1], d_ = v[0], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (uint64_t)((int64_t)(int32_t)e >> 16); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[0] = r_; }  // ssra
  goto L_53b1e8;
L_53b180:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6698))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6700))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1a56ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6740))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0xd2ULL);
  x[0] = x[8] + (1344);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x94ee19UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x541eacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14PrintAsciiPolyPmssPKc
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6740))), 2); x[21] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6742))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6744))), 2); x[20] = (uint64_t)t; }
L_53b1c0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6704))), 4); x[22] = (uint64_t)t; }
  goto L_53b530;
L_53b1c8:;
  x[13] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6760))), 8); x[11] = (uint64_t)t; }
  if (x[11] != 0) goto L_53b0c4;
  goto L_53b0fc;
L_53b1e0:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53b3e4;
L_53b1e8:;
  x[11] = (uint32_t)(0x1ULL);
  x[12] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[13]) : 0);
  x[14] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[15] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[15] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[13]) : 0);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (41))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6714))), &t, 2); }
  x[12] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[14] / (int32_t)(uint32_t)x[13]) : 0);
  x[10] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[13]) : 0);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[8] + (6718))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6716))), &t, 2); }
L_53b214:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (49))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6784))), 8); x[12] = (uint64_t)t; }
  if (x[12] == 0) goto L_53b2b8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (254))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (256))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (258))), 2); x[12] = (uint32_t)(int32_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[13]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[14] << 32);
  x[13] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6792))), 8); x[14] = (uint64_t)t; }
  if (x[14] == 0) goto L_53b260;
L_53b240:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (254))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (256))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (258))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  v[1] = (u128)(uint64_t)((uint32_t)x[15]);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[16] << 32);
  v[0] = lift_vi(0, v[0], v[1], 32, 2);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
L_53b260:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6800))), 8); x[14] = (uint64_t)t; }
  if (x[14] == 0) goto L_53b288;
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (254))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (256))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (258))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  v[1] = (u128)(uint64_t)((uint32_t)x[15]);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[16] << 32);
  v[0] = lift_vi(0, v[0], v[1], 32, 2);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
L_53b288:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6808))), 8); x[14] = (uint64_t)t; }
  if (x[14] == 0) goto L_53b2cc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (254))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (256))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (258))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[0] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[17]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  goto L_53b2dc;
L_53b2b8:;
  x[13] = (uint32_t)(0ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6792))), 8); x[14] = (uint64_t)t; }
  if (x[14] != 0) goto L_53b240;
  goto L_53b260;
L_53b2cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53b3ec;
  x[16] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[15] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
L_53b2dc:;
  x[14] = (uint32_t)(0ULL);
  x[17] = (uint32_t)(0x1ULL);
  x[16] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[16] / (int32_t)(uint32_t)x[13]) : 0);
  x[15] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[13]) : 0);
  x[12] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[13]) : 0);
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[9] + (49))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[8] + (6722))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[8] + (6724))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6726))), &t, 2); }
  if ((uint32_t)x[11] == 0) goto L_53b3f4;
L_53b304:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6714))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[14] >> 0) & 1) == 0) goto L_53b320;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53b37c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x2ULL);
  goto L_53b384;
L_53b320:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6722))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6716))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6724))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6718))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6726))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  if ((fn == fv)) goto L_53b3b0;
  x[22] = (uint32_t)(0x4d8ULL);
  goto L_53b4b4;
L_53b37c:;
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[11] = (uint32_t)(0x4ULL);
L_53b384:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6716))), 2); x[23] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6718))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[21] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[11]) : 0);
  x[0] = x[12] + (1344);
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0xd2ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x93efcbUL);
  goto L_53b4ac;
L_53b3b0:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53b5d4;
  x[9] = (uint32_t)(0xb4ULL);
  x[10] = (uint32_t)(0xffffffffffffc0b8ULL);
  x[11] = (uint32_t)(0xffffffff99999999ULL);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 35);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)(0x4d8ULL);
  x[22] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  goto L_53b4b4;
L_53b3e4:;
  x[11] = (uint32_t)(0ULL);
  goto L_53b214;
L_53b3ec:;
  x[14] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[11] != 0) goto L_53b304;
L_53b3f4:;
  if ((((uint32_t)x[14] >> 0) & 1) == 0) goto L_53b474;
  x[10] = (uint32_t)(0x19c6ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_53b414;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53b414;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2568))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53b61c;
L_53b414:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6732))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6736))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[11] = (uint32_t)((uint32_t)x[9] + (160));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 2));
  x[9] = (uint32_t)((uint32_t)x[9] + (163));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[10] + (3180));
  x[10] = (uint32_t)((uint32_t)x[10] + (3187));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 2));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[0] = x[8] + (1344);
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0xd2ULL);
  x[22] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  x[3] = (uint64_t)&LIFT_DATA_AT(0x93e095UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x541eacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14PrintAsciiPolyPmssPKc
  x[23] = (uint32_t)(0ULL);
  goto L_53b4b4;
L_53b474:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6722))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6724))), 2); x[23] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6726))), 2); x[20] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  x[0] = x[8] + (1344);
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0x6aULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x920d36UL);
L_53b4ac:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x541eacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14PrintAsciiPolyPmssPKc
L_53b4b0:;
  x[22] = (uint32_t)(0x424ULL);
L_53b4b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6740))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53b4d4;
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (6740))), &t, 2); }
  goto L_53b4d8;
L_53b4d4:;
  x[21] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
L_53b4d8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6742))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53b4f8;
  x[9] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[8] + (6742))), &t, 2); }
  goto L_53b4fc;
L_53b4f8:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
L_53b4fc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6744))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53b518;
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (6744))), &t, 2); }
  goto L_53b51c;
L_53b518:;
  x[20] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
L_53b51c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6748))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53b5cc;
L_53b530:;
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((x[8] + (6748))), &t, 4); }
L_53b534:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6728))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6730))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6732))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6736))), 4); x[16] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  x[12] = (uint32_t)(0xaaabULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[13]);
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[15]);
  x[17] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[16]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[14] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[17] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[17] = x[10] >> 63;
  x[10] = x[10] >> 34;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[17]);
  x[17] = x[9] >> 63;
  x[9] = x[9] >> 34;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[17]);
  x[17] = x[14] >> 63;
  x[14] = x[14] >> 34;
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[17]);
  x[17] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 34);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[17]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[16]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6728))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6730))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6732))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6736))), &t, 4); }
  goto L_53aff4;
L_53b5cc:;
  x[22] = (uint32_t)((uint32_t)x[10]);
  goto L_53b534;
L_53b5d4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xa0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53b4b0;
  x[22] = (uint32_t)(0x3e8ULL);
  if (fz) goto L_53b4b4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xefULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53b4b4;
  x[9] = (uint32_t)(0xffffffffffffffc4ULL);
  x[10] = (uint32_t)(0x2580ULL);
  x[11] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)(0x3e8ULL);
  x[22] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  goto L_53b4b4;
L_53b61c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (296))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53b654;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6816))), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xaULL);
  x[12] = (uint32_t)(0x6ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10] * (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  goto L_53b658;
L_53b654:;
  x[9] = (uint32_t)((uint32_t)x[9] + (20));
L_53b658:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6728))), &t, 2); }
  x[9] = (uint32_t)(0x1a4aULL);
  x[10] = (uint32_t)(0xa00000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 4); }
  x[10] = (uint32_t)(0x424ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6736))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  x[0] = x[9] + (1344);
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0xd2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x944e84UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x541eacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14PrintAsciiPolyPmssPKc
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_53af48(0x53af48UL, (void *)&asm_53af48);
